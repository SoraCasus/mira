# MiraEditor Technical Design Document

## Overview

**MiraEditor** is a Qt6-based game editor for the MiraEngine ecosystem. It provides a modular, extensible environment for visual scene editing, asset management, live game preview, and console interaction. MiraEditor dynamically loads game logic (Sandbox DLL/SO) and supports hot-reloading for rapid iteration.

---

## Architecture

### Main Components

- **MiraEditorWindow**: Main application window, manages dock widgets and central game view.
- **MiraWidget**: OpenGL viewport for live game rendering.
- **ConsoleWidget**: Interactive log and command console.
- **Dock Widgets**: Navigator, Inspector, VFS, Console.

---

## Class Overview

### MiraEditorWindow

```cpp
class MiraEditorWindow : public QMainWindow {
 Q_OBJECT
public:

explicit MiraEditorWindow(QWidget* parent = nullptr);
 ~MiraEditorWindow() override;

private:
 void SetupUI(); // Initializes all dock widgets and central widget.

 ConsoleWidget* m_ConsoleWidget; // Console dock widget.
 MiraWidget*    m_GameWidget;    // Central OpenGL game view.
 QDockWidget*   m_NavigatorDock; // Navigator dock.
 QDockWidget*   m_ConsoleDock;   // Console dock.
 QDockWidget*   m_VFSDock;       // Virtual File System dock.
 QDockWidget*   m_InspectorDock; // Inspector dock.
};
```

#### Function Documentation

- **SetupUI**: Sets up all dock widgets, central widget, and window properties.

---

### MiraWidget

```cpp
class MiraWidget : public QOpenGLWidget, protected QOpenGLFunctions {
 Q_OBJECT
public:
 explicit MiraWidget(QWidget* parent = nullptr);
 ~MiraWidget() override;

protected:
 void initializeGL() override; // Initializes OpenGL context and Mira::Renderer.
 void paintGL() override;      // Renders the current frame.
 void resizeGL(int width, int height) override; // Handles viewport resizing.

private:
 std::unique_ptr<Mira::Renderer> m_Renderer; // Engine renderer instance.
};
```

#### Function Documentation

- **initializeGL**: Sets up OpenGL context and initializes the renderer.
- **paintGL**: Draws the current frame using MiraEngine.
- **resizeGL**: Updates the renderer viewport on resize.

---

### ConsoleWidget

```cpp
class ConsoleWidget : public QWidget {
 Q_OBJECT
public:
 explicit ConsoleWidget(QWidget* parent = nullptr);
 ~ConsoleWidget() override;

public slots:
 void OnLogReceived(
  int level, const char* timestamp, const char* source,
  const char* logger, const char* message, const char* threadId
 ); // Receives log messages and updates the log view.

signals:
 void LogReceived(
  int level, const char* timestamp, const char* source,
  const char* logger, const char* message, const char* threadId
 ); // Emitted from log callback for thread-safe delivery.

private slots:
 void OnCommandEntered(); // Handles user command input.

private:
 QVBoxLayout*        m_Layout;    // Main layout.
 QTreeView*          m_LogView;   // Log display view.
 QLineEdit*          m_InputLine; // Command input line.
 QStandardItemModel* m_LogModel;  // Log data model.
};
```

#### Function Documentation

- **OnLogReceived**: Slot for receiving and displaying log entries.
- **LogReceived**: Signal for thread-safe log delivery.
- **OnCommandEntered**: Processes commands entered by the user (e.g., "clear").

---

### LogItemDelegate

```cpp
class LogItemDelegate : public QStyledItemDelegate {
 Q_OBJECT
public:
 explicit LogItemDelegate(QObject* parent = nullptr);

 void paint(QPainter* painter, const QStyleOptionViewItem& option, const QModelIndex& index) const override;
 // Customizes painting of log level column with color coding.
};
```

---

## UML Class Diagram

```mermaid
classDiagram
    MiraEditorWindow "1" --> "1" MiraWidget
    MiraEditorWindow "1" --> "1" ConsoleWidget
    MiraEditorWindow "1" --> "1" QDockWidget : m_NavigatorDock
    MiraEditorWindow "1" --> "1" QDockWidget : m_InspectorDock
    MiraEditorWindow "1" --> "1" QDockWidget : m_VFSDock
    MiraEditorWindow "1" --> "1" QDockWidget : m_ConsoleDock

    MiraWidget --|> QOpenGLWidget
    MiraWidget --|> QOpenGLFunctions

    ConsoleWidget --|> QWidget
    ConsoleWidget "1" --> "1" QVBoxLayout
    ConsoleWidget "1" --> "1" QTreeView
    ConsoleWidget "1" --> "1" QLineEdit
    ConsoleWidget "1" --> "1" QStandardItemModel

    LogItemDelegate --|> QStyledItemDelegate
    ConsoleWidget "1" --> "1" LogItemDelegate
```

---

## Sequence Diagram: Log Message Flow

```mermaid
sequenceDiagram
    participant MiraEngine
    participant Log_Callback
    participant ConsoleWidget
    participant QtMainThread

    MiraEngine->>Log_Callback: Emit log event (level, timestamp, ...)
    Log_Callback->>ConsoleWidget: emit LogReceived(...)
    ConsoleWidget->>QtMainThread: OnLogReceived(...)
    QtMainThread->>ConsoleWidget: Update log view
```

---

## Sequence Diagram: Editor Startup

```mermaid
sequenceDiagram
    participant Main
    participant QApplication
    participant MiraEditorWindow
    participant MiraWidget
    participant ConsoleWidget

    Main->>QApplication: Create app
    Main->>MiraEditorWindow: Create window
    MiraEditorWindow->>MiraWidget: Create game view
    MiraEditorWindow->>ConsoleWidget: Create console
    MiraEditorWindow->>MiraEditorWindow: SetupUI()
    MiraEditorWindow->>MiraEditorWindow: Show window
```

---

## Extensibility

- **Dock Widgets**: Add new tools via QDockWidget.
- **ConsoleWidget**: Extend command handling for custom editor commands.
- **MiraWidget**: Integrate additional rendering or input features.
- **Plugin System**: Future support for editor plugins.

---

## Threading & Safety

- Log messages are delivered via Qt signals/slots for thread safety.
- Renderer runs on the main GUI thread.

---

## Summary

MiraEditor is designed for modularity, extensibility, and rapid iteration. Its architecture leverages Qt6 for UI, MiraEngine for rendering, and a robust signal/slot system for thread-safe communication.
