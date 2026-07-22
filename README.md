<div align="center">

# 🚀 NovaEditor

### A lightweight visual 3D node-based editor built with C++, raylib, Dear ImGui, rlImGui and imnodes.

---

![C++](https://img.shields.io/badge/C%2B%2B-17-blue.svg)
![CMake](https://img.shields.io/badge/CMake-Build-red.svg)
![raylib](https://img.shields.io/badge/raylib-6.0-black.svg)
![Dear ImGui](https://img.shields.io/badge/Dear%20ImGui-GUI-blueviolet.svg)
![imnodes](https://img.shields.io/badge/imnodes-Node%20Editor-success.svg)
![Platform](https://img.shields.io/badge/Platform-Windows-success.svg)

</div>

---

# 📖 Overview

**NovaEditor** is a lightweight visual 3D editor developed in **C++** using **raylib**, **Dear ImGui**, **rlImGui**, and **imnodes**.

The project demonstrates the core components of a simple editor application by combining a real-time 3D scene with an entity management system, an inspector panel, and a node-based visual scripting interface.

Its primary goal is to provide a clean foundation for experimenting with editor architecture and visual node systems.

---

# ✨ Features

## 🖥️ Scene Editor

- Interactive 3D viewport
- Real-time scene rendering
- Orbit camera controls
- Grid and axis visualization

---

## 📂 Entity Management

- Hierarchy panel
- Add Cube
- Add Sphere
- Delete selected entity
- Entity selection

---

## 🔧 Inspector

Edit entity properties in real time.

Supported properties:

- Name
- Visibility
- Position
- Rotation
- Scale
- Color

---

## 🔗 Visual Node Graph

Each entity owns an independent node graph.

Current node system includes:

- Number Node
- Add Node
- Set Position X Node

Example workflow:

```
Number A
      \
       Add ─────► Set Position X
      /
Number B
```

During **Play Mode**, the graph evaluates the connected nodes and updates the selected entity's X position.

---

# 🎮 Play Mode

The editor provides two working modes.

### Edit Mode

- Edit entities
- Modify node graphs
- Change transforms
- Configure the scene

### Play Mode

- Execute node graphs
- Apply graph results to entities
- Preview runtime behavior

---

# 🖱️ Controls

| Action | Control |
|---------|----------|
| Orbit Camera | Alt + Left Mouse |
| Pan Camera | Shift + Left Mouse |
| Zoom | Mouse Wheel or +/- |
| Select Entity | Hierarchy Panel |

---

# 🛠️ Technologies

- C++17
- raylib 6.0
- Dear ImGui
- rlImGui
- imnodes
- CMake

---

# ⚙️ Build

Clone the repository

```bash
git clone https://github.com/ipekdemirel/NovaEditor.git
```

Generate build files

```bash
cmake -S . -B build
```

Build

```bash
cmake --build build --config Debug
```

Run

```
build/bin/Debug/NovaEditor.exe
```

---

# 🎯 Project Goals

- Learn editor architecture
- Practice Dear ImGui integration
- Explore node-based programming concepts
- Build a lightweight visual editor using modern C++

---

# 📄 License

This project is distributed under the **zlib License**.
