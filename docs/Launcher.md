# MiraEngine Launcher Technical Design

## Overview

The **Launcher** is a standalone executable responsible for initializing, configuring, and launching games built with MiraEngine. MiraEngine is statically linked at compile time. The Launcher provides a user interface for configuration, dynamically loads the Sandbox game logic library, and manages the game loop lifecycle.

---

## Architecture

### Main Responsibilities

- Present configuration UI (graphics, controls, mods)
- Load Sandbox shared library (game logic)
- Pass configuration to engine/game
- Start and manage the game loop
- Handle errors and dynamic reloads

---

## Class Diagram (UML)

```mermaid
classDiagram
    class LauncherApp {
        +int Run()
        +void ShowConfigUI()
        +void LoadSandbox()
        +void StartGameLoop()
        +void UnloadSandbox()
        +void HandleError(string)
    }
    class SandboxLoader {
        +bool Load(const std::string& path)
        +void Unload()
        +void* GetSymbol(const std::string& name)
    }
    class ConfigManager {
        +bool LoadConfig(const std::string& file)
        +bool SaveConfig(const std::string& file)
        +GameConfig GetConfig()
        +void SetConfig(const GameConfig&)
    }
    class GameConfig {
        +GraphicsSettings Graphics
        +ControlSettings Controls
        +ModSettings Mods
    }
    LauncherApp --> SandboxLoader
    LauncherApp --> ConfigManager
    ConfigManager --> GameConfig
```

---

## Key Classes & Function Declarations

### LauncherApp

```cpp
// filepath: f:\Mira\docs\Launcher.md
class LauncherApp {
public:
    /**
     * Entry point for the launcher application.
     * @return Exit code.
     */
    int Run();

    /**
     * Displays the configuration UI to the user.
     */
    void ShowConfigUI();

    /**
     * Loads the Sandbox (game logic) shared library.
     */
    void LoadSandbox();

    /**
     * Starts the main game loop.
     */
    void StartGameLoop();

    /**
     * Unloads the Sandbox shared library.
     */
    void UnloadSandbox();

    /**
     * Handles errors and displays messages to the user.
     * @param error Error message.
     */
    void HandleError(const std::string& error);
};
```

### SandboxLoader

```cpp
// filepath: f:\Mira\docs\Launcher.md
class SandboxLoader {
public:
    /**
     * Loads the sandbox shared library from the given path.
     * @param path Path to the DLL/SO.
     * @return True if successful.
     */
    bool Load(const std::string& path);

    /**
     * Unloads the sandbox shared library.
     */
    void Unload();

    /**
     * Retrieves a symbol from the loaded library.
     * @param name Symbol name.
     * @return Pointer to symbol, or nullptr if not found.
     */
    void* GetSymbol(const std::string& name);
};
```

### ConfigManager & GameConfig

```cpp
// filepath: f:\Mira\docs\Launcher.md
struct GraphicsSettings {
    int ResolutionWidth;
    int ResolutionHeight;
    bool Fullscreen;
    int VSync;
    // ...other graphics options...
};

struct ControlSettings {
    std::map<std::string, int> KeyBindings;
    // ...other control options...
};

struct ModSettings {
    std::vector<std::string> EnabledMods;
    // ...other mod options...
};

struct GameConfig {
    GraphicsSettings Graphics;
    ControlSettings Controls;
    ModSettings Mods;
};

class ConfigManager {
public:
    /**
     * Loads configuration from file.
     * @param file Path to config file.
     * @return True if successful.
     */
    bool LoadConfig(const std::string& file);

    /**
     * Saves configuration to file.
     * @param file Path to config file.
     * @return True if successful.
     */
    bool SaveConfig(const std::string& file);

    /**
     * Gets the current configuration.
     * @return GameConfig struct.
     */
    GameConfig GetConfig();

    /**
     * Sets the current configuration.
     * @param config New configuration.
     */
    void SetConfig(const GameConfig& config);
};
```

---

## Sequence Diagram: Launcher Startup

```mermaid
sequenceDiagram
    participant User
    participant LauncherApp
    participant ConfigManager
    participant SandboxLoader

    User->>LauncherApp: Start application
    LauncherApp->>ConfigManager: Load config
    LauncherApp->>User: Show config UI
    User->>LauncherApp: Confirm settings
    LauncherApp->>SandboxLoader: Load Sandbox DLL/SO
    LauncherApp->>LauncherApp: Start game loop
```

---

## Sequence Diagram: Game Loop

```mermaid
sequenceDiagram
    participant LauncherApp
    participant SandboxLoader

    loop Each Frame
        LauncherApp->>SandboxLoader: Call game logic update
    end
```

---

## Error Handling

- All dynamic library operations for Sandbox are wrapped with error handling.
- If loading fails, `HandleError()` displays a message and offers retry/exit options.

---

## Extensibility

- Mod support via asset mounting and mod configuration.
- Future plugin support for custom launch features.

---

## Summary

The Launcher is designed for robustness, modularity, and user configurability. MiraEngine is statically linked at compile time. The Launcher acts as the bridge between end-users and the MiraEngine ecosystem, dynamically loading only the Sandbox game logic at runtime to ensure a smooth startup and runtime experience.
    LauncherApp->>ConfigManager: Load config
    LauncherApp->>User: Show config UI
    User->>LauncherApp: Confirm settings
    LauncherApp->>EngineLoader: Load MiraEngine DLL/SO
    LauncherApp->>SandboxLoader: Load Sandbox DLL/SO
    LauncherApp->>LauncherApp: Start game loop
```

---

## Sequence Diagram: Game Loop

```mermaid
sequenceDiagram
    participant LauncherApp
    participant EngineLoader
    participant SandboxLoader

    loop Each Frame
        LauncherApp->>EngineLoader: Call update/render
        LauncherApp->>SandboxLoader: Call game logic update
    end
```

---

## Error Handling

- All dynamic library operations are wrapped with error handling.
- If loading fails, `HandleError()` displays a message and offers retry/exit options.

---

## Extensibility

- Mod support via asset mounting and mod configuration.
- Future plugin support for custom launch features.

---

## Summary

The Launcher is designed for robustness, modularity, and user configurability. It acts as the bridge between end-users and the MiraEngine ecosystem, ensuring a smooth startup and runtime experience.
