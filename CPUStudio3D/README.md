# CPU Studio 3D — prototype 0.1.0

A local Windows C++ prototype for a CPU-rendered 3D editor. This first milestone opens a window and draws a rotating cube using a software rasterizer and a CPU-side color/depth buffer. It does not use Direct3D, OpenGL, Vulkan, or a GPU rendering pipeline.

## Build (MSYS2 UCRT64)

Open the **MSYS2 UCRT64** terminal, then run:

```bash
cd /c/path/to/CPUStudio3D
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build -j
```

Run `build/CPUStudio3D.exe`.

## Current limits

- Prototype only: rotating cube, not yet a full modeling application.
- Fixed 960x600 software framebuffer.
- Windows desktop composition may still use some GPU memory; the application does not allocate a 3D GPU context or GPU textures.
- Next milestones: resizable viewport, camera controls, mesh data model, object selection, transform tools, save/load project format, then mesh editing and animation.
# CPUStudio3D

**A Lightweight, CPU-Based 3D Modeling and Animation Studio**

CPUStudio3D is an independent software project focused on building a lightweight 3D modeling and animation application using C++.

The main goal is to provide essential 3D creation tools while minimizing dependence on dedicated graphics hardware. The project is designed with CPU-based processing and software rendering in mind, making it suitable for computers with limited GPU resources.

## Project Goals

- Create and edit 3D models.
- Build and manage 3D scenes.
- Support object transformations, including moving, rotating, and scaling.
- Develop a skeletal animation system.
- Provide tools for keyframe-based animation.
- Implement a CPU-based software rendering engine.
- Optimize memory usage and performance.
- Maintain a modular and extensible architecture.

## Technology

- **Primary Language:** C++
- **Build System:** CMake
- **Target Platform:** Windows 10 / Windows 11
- **Rendering Approach:** CPU-based software rendering
- **Development Philosophy:** Lightweight, modular, and efficient.

## Project Structure

```text
CPUStudio3D/
├── src/
├── engine/
│   ├── renderer/
│   ├── geometry/
│   ├── mathematics/
│   ├── memory/
│   └── animation/
├── editor/
│   ├── viewport/
│   ├── panels/
│   ├── tools/
│   └── interface/
├── assets/
├── projects/
├── build/
├── CMakeLists.txt
└── README.md
```

## Development Status

CPUStudio3D is currently under development.

The architecture and core systems are planned to be developed incrementally, with a focus on reliability, performance, and maintainability.

## Vision

The long-term vision is to create a capable 3D modeling and animation environment that makes professional-style 3D workflows more accessible, even on hardware with limited graphics capabilities.

---

**CPUStudio3D — Creating 3D worlds, powered by the CPU.**
