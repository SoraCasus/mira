# MiraEngine Project Design Document

## Overview
**MiraEngine** is a modular, ECS-focused game engine designed for flexibility and rapid iteration. It is distributed as a shared library (`DLL/SO`) and supports dynamic game code reloading, a Qt6-powered editor, and a launcher for end-user configuration.

## Components

### 1. MiraEngine (`DLL/SO`)
- **Purpose:** Core engine, ECS architecture, asset management, rendering, input, and scripting.
- **Exports:** ECS API, asset loading (see `VirtualFileSystem.hpp`), scene management, event system.
- **Usage:** Linked by both MiraEditor and Sandbox.

### 2. MiraEditor (Qt6 UI)
- **Purpose:** Visual development environment for games.
- **Features:**
  - Scene editing
  - Asset import
  - ECS entity/component management
  - Dynamically loads/compiles Sandbox `DLL/SO` for live game preview
  - Hot-reload support for rapid iteration
- **Dependencies:** Qt6, MiraEngine `DLL/SO`

### 3. Sandbox (`DLL/SO`)
- **Purpose:** User-authored game logic and content.
- **Structure:** Compiled as a shared library, loaded by MiraEditor and Launcher.
- **Features:** Custom ECS systems, game scenes, scripts.
- **Reloading:** Supports dynamic reloading in MiraEditor for live updates.

### 4. Launcher (Executable)
- **Purpose:** End-user application for launching games.
- **Features:**
  - Simple UI for configuration (graphics, controls, mods)
  - Loads MiraEngine and Sandbox `DLL/SO`
  - Starts the game loop after configuration

## Dynamic Loading & Reloading
- **Editor:** Uses OS-specific APIs (e.g., `QLibrary` on Qt/Windows, `dlopen` on Linux) to load/unload Sandbox `DLL/SO`.
- **Hot Reload:** Editor recompiles Sandbox on code changes, unloads previous `DLL/SO`, loads new version, and updates game state.

## Asset Management
- **VirtualFileSystem:** Unified API for asset loading from disk or packed files (see `VirtualFileSystem.hpp`).
- **PackFile:** Supports asset packing for distribution.
- **NativeFileSystem:** Direct disk access for development.

## Build & Distribution
- **MiraEngine:** Built as `DLL/SO` for cross-platform use.
- **Sandbox:** Built as `DLL/SO`, loaded at runtime.
- **Editor/Launcher:** Built as executables, link to MiraEngine `DLL/SO`.

## Extensibility
- **ECS:** Users extend via custom components/systems in Sandbox.
- **Editor:** Plugin system for custom tools.
- **Launcher:** Supports mod packs via asset mounting.

## Summary
This design enables rapid development, live iteration, and modular deployment for games built with MiraEngine. The separation of engine, editor, sandbox, and launcher ensures flexibility for both developers and end-users.