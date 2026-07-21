<div align="center">

# Nova Editor

### A Modern 3D Editor built with C++, raylib, Dear ImGui and imnodes

<p align="center">
<img src="https://img.shields.io/badge/C%2B%2B-17-00599C?style=for-the-badge&logo=cplusplus&logoColor=white">
<img src="https://img.shields.io/badge/CMake-Build%20System-064F8C?style=for-the-badge&logo=cmake&logoColor=white">
<img src="https://img.shields.io/badge/raylib-6.0-black?style=for-the-badge">
<img src="https://img.shields.io/badge/Dear%20ImGui-1.92-blue?style=for-the-badge">
<img src="https://img.shields.io/badge/rlImGui-Integration-orange?style=for-the-badge">
<img src="https://img.shields.io/badge/imnodes-Node%20Editor-success?style=for-the-badge">
<img src="https://img.shields.io/badge/Platform-Windows-0078D6?style=for-the-badge&logo=windows">
</p>

*A lightweight 3D editor featuring an interactive viewport and a visual node-based interface.*

</div>

---

# About

Nova Editor is a lightweight 3D editor written in modern **C++** using **raylib**, **Dear ImGui**, **rlImGui**, and **imnodes**.

The project focuses on building a modern editor from the ground up rather than relying on an existing game engine. By combining a real-time rendering pipeline with an immediate-mode graphical interface and a visual node system, Nova Editor provides a clean and extensible foundation for interactive 3D applications.

The editor is designed around a modular architecture, allowing each subsystem—from rendering and editor windows to node interactions—to evolve independently while keeping the codebase organized, maintainable, and easy to extend.

---

# Features

- Real-time 3D viewport
- Node-based editor powered by **imnodes**
- Dear ImGui interface integrated with **raylib**
- Dockable editor layout
- Written in modern **C++17**
- CMake build system
- Modular architecture

---

# Technology Stack

| Technology | Purpose |
|------------|---------|
| **C++17** | Core programming language |
| **raylib 6.0** | Rendering, windowing and input |
| **Dear ImGui** | Immediate-mode graphical user interface |
| **rlImGui** | Integration layer between raylib and Dear ImGui |
| **imnodes** | Visual node editor |
| **CMake** | Cross-platform build system |

---

# Build

## Requirements

- C++17 compatible compiler
- CMake 3.20 or newer
- Git

## Clone

```bash
git clone https://github.com/ipekdemirel/NovaEditor.git
cd NovaEditor
```

## Build

```bash
cmake -S . -B build
cmake --build build --config Release
```

## Run

```bash
.\build\Release\NovaEditor.exe
```

> Depending on your compiler or generator, the executable location may vary.

---

# Dependencies

Nova Editor is built using the following open-source libraries:

| Library | Purpose |
|---------|---------|
| **raylib** | Rendering, window management and input handling |
| **Dear ImGui** | Immediate-mode graphical user interface |
| **rlImGui** | Integration between raylib and Dear ImGui |
| **imnodes** | Visual node editor implementation |

---

# License

This project is licensed under the **MIT License**.

See the [LICENSE](LICENSE) file for more information.
