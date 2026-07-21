# VisualNode3DEditor

A professional **node-based 3D editor** built with **C++**, **raylib**, **Dear ImGui**, **rlImGui**, and **imnodes**.

The project aims to provide a visual scripting environment where users can manipulate 3D entities through interconnected nodes instead of writing traditional code.

---

## Preview

> Screenshots and demo GIFs will be added here.

---

# Features

- 3D Viewport
- Entity Hierarchy
- Inspector Panel
- Node Graph Editor
- Play / Stop Mode
- One Graph Per Entity
- Visual Scripting
- CMake Build System

---

# Implemented Nodes

### Basic

- Number

### Math

- Add

### Vector

- Make Vector3

### Transform

- Set Position

---

# Technologies

| Technology | Purpose |
|------------|---------|
| C++17 | Main Programming Language |
| CMake | Build System |
| raylib | Rendering |
| Dear ImGui | GUI |
| rlImGui | raylib + ImGui Integration |
| imnodes | Node Editor |

---

# Folder Structure

```
VisualNode3DEditor
│
├── include/
├── src/
├── imnodes/
├── raylib-6.0/
│
├── CMakeLists.txt
├── README.md
└── VisualNode3DGraph.vng
```

---

# Build

## Configure

```bash
cmake -S . -B cmake-build -G "Visual Studio 18 2026" -A x64
```

## Build

```bash
cmake --build cmake-build --config Debug
```

## Run

```text
cmake-build/bin/Debug/VisualNode3DEditor.exe
```

---

# Current Architecture

```
Entity
   │
   ├──────────────┐
   │              │
Hierarchy     Inspector
                    │
              Node Graph
                    │
        Number → Add → MakeVector3
                          │
                    SetPosition
                          │
                     3D Entity
```

---

# Roadmap

## Version 1.1

- Save / Load
- More Node Types

## Version 1.2

- Undo / Redo
- Copy / Paste Nodes

## Version 1.3

- Gameplay Nodes
- Events

## Version 2.0

- Lua Scripting
- Runtime Graph Execution
- Custom Nodes

---

# Author

Developed as a university / internship project using modern C++ and node-based architecture.

---

# License

This project is intended for educational purposes.