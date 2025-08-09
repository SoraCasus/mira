# Sandbox Technical Design Document

## Overview

**Sandbox** is a user-authored shared library (`DLL/SO`) that defines custom game logic for MiraEngine. It is dynamically loaded by both MiraEditor and Launcher. For a simple "Hello World" application, Sandbox provides the minimal implementation of a game scene and system that prints "Hello World" to the log or screen.

---

## Architecture

### Main Responsibilities

- Define entry points for MiraEngine to discover and initialize game logic.
- Register custom ECS systems and components.
- Implement a basic system that outputs "Hello World".

---

## Class & Function Declarations

### Entry Points

Sandbox must export the following C-style functions for MiraEngine to load and initialize the game logic:

```cpp
extern "C" {

/**
 * Called by MiraEngine when the Sandbox DLL/SO is loaded.
 * Used to register systems, components, and scenes.
 */
MIRA_API void RegisterSandbox();

/**
 * Called by MiraEngine to unload and cleanup Sandbox resources.
 */
MIRA_API void UnregisterSandbox();

}
```

---

### Example System: HelloWorldSystem

```cpp
// filepath: f:\Mira\docs\Sandbox.md
namespace Sandbox {

/**
 * A simple ECS system that prints "Hello World" once on startup.
 */
class HelloWorldSystem : public Mira::ISystem {
public:
    /**
     * Called when the system is initialized.
     * @param world Reference to the ECS world.
     */
    void OnInit(Mira::World& world) override;

    /**
     * Called every frame.
     * @param world Reference to the ECS world.
     * @param dt Delta time since last frame.
     */
    void OnUpdate(Mira::World& world, float dt) override;
};

}
```

#### Function Documentation

- **OnInit**: Invoked when the system is registered; prints "Hello World" to the log.
- **OnUpdate**: For this example, does nothing.

---

### Registration Example

```cpp
// filepath: f:\Mira\docs\Sandbox.md
extern "C" MIRA_API void RegisterSandbox() {
    // Register HelloWorldSystem with the engine's ECS world.
    Mira::RegisterSystem<Sandbox::HelloWorldSystem>();
}

extern "C" MIRA_API void UnregisterSandbox() {
    // Cleanup if needed (not required for HelloWorldSystem).
}
```

---

## UML Class Diagram

```mermaid
classDiagram
    class Mira::ISystem {
        <<interface>>
        +void OnInit(Mira::World&)
        +void OnUpdate(Mira::World&, float)
    }
    class Sandbox::HelloWorldSystem {
        +void OnInit(Mira::World&)
        +void OnUpdate(Mira::World&, float)
    }
    Mira::ISystem <|.. Sandbox::HelloWorldSystem
```

---

## Sequence Diagram: Sandbox Initialization

```mermaid
sequenceDiagram
    participant MiraEngine
    participant SandboxDLL
    participant HelloWorldSystem

    MiraEngine->>SandboxDLL: Load DLL/SO
    MiraEngine->>SandboxDLL: Call RegisterSandbox()
    SandboxDLL->>MiraEngine: Register HelloWorldSystem
    MiraEngine->>HelloWorldSystem: OnInit(world)
    HelloWorldSystem->>MiraEngine: Log "Hello World"
```

---

## Sequence Diagram: Frame Update

```mermaid
sequenceDiagram
    participant MiraEngine
    participant HelloWorldSystem

    loop Each Frame
        MiraEngine->>HelloWorldSystem: OnUpdate(world, dt)
        HelloWorldSystem->>MiraEngine: (no-op)
    end
```

---

## Summary

Sandbox for a "Hello World" application consists of:

- Exported entry points for registration and cleanup.
- A single ECS system (`HelloWorldSystem`) that prints "Hello World" on initialization.
- No custom components or scene logic required for this minimal example.

This structure allows MiraEngine to discover and execute user-defined game logic with minimal boilerplate.

