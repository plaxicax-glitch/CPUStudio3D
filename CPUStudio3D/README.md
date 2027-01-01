# CPUStudio3D — Prototype 0.1.0

**A Lightweight, CPU-Based 3D Modeling and Animation Engine**

CPUStudio3D is an independent C++ project focused on developing a lightweight 3D modeling and animation application using CPU-based software rendering.

The project aims to minimize dependence on dedicated graphics hardware and make 3D creation more accessible on computers with limited GPU resources.

## Current Version: 0.1.0

The first prototype demonstrates the foundation of the rendering engine.

### Implemented Features

- Opens a native Windows application window.
- Renders a rotating 3D cube.
- Uses a CPU-based software rasterizer.
- Uses CPU-side color and depth buffers.
- Does not create a Direct3D, OpenGL, or Vulkan rendering context.
- Does not rely on a GPU-based 3D rendering pipeline.

### Current Limitations

- This is an early prototype, not a complete 3D modeling application.
- The viewport currently uses a fixed resolution of 960 × 600 pixels.
- Camera controls and interactive object selection are not yet implemented.
- Mesh editing and animation tools are not yet available.
- Windows desktop composition may still use some GPU resources. The application does not directly allocate a 3D GPU rendering context or GPU textures.

## Build Instructions

### Requirements

- Windows 10 or Windows 11
- MSYS2 UCRT64
- GCC / G++
- CMake
- MinGW Makefiles

### Build Steps

Open the **MSYS2 UCRT64** terminal and navigate to the project directory:

```bash
cd /c/path/to/CPUStudio3D
```

Configure the project:

```bash
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
```

Compile:

```bash
cmake --build build -j
```

Run the application:

```bash
./build/CPUStudio3D.exe
```

Replace `/c/path/to/CPUStudio3D` with your actual project directory.

## Project Architecture

The planned architecture is organized into independent modules:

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

## Development Roadmap

The project will be developed incrementally.

### Phase 1 — Rendering Foundation

- [x] Basic application window
- [x] CPU-based software rasterizer
- [x] Color buffer
- [x] Depth buffer
- [x] Rotating cube demonstration

### Phase 2 — Interactive Viewport

- [x] Resizable viewport
- [x] Camera movement and rotation
- [x] Zoom controls
- [x] Object selection

### Phase 3 — Geometry System

- [x] Mesh data structures
- [x] Vertex and face management
- [x] Object transformations
- [x] Basic mesh editing

### Phase 4 — Project Management

- [x] Project file format
- [x] Save and load functionality
- [x] Scene management
- [x] Asset management

### Phase 5 — Animation

- [x] Keyframe animation
- [x] Timeline
- [x] Skeletal animation
- [x] Animation playback and export

## Technology Stack

| Component            | Technology             |
| -------------------- | ---------------------- |
| Programming Language | C++                    |
| Build System         | CMake                  |
| Compiler             | GCC / G++              |
| Target Platform      | Windows 10 / 11        |
| Rendering            | CPU Software Rendering |
| Graphics API         | No GPU-based 3D API    |

## Design Philosophy

CPUStudio3D is built around several core principles:

1. **CPU First:** Perform the primary 3D rendering and processing tasks on the CPU.
2. **Low GPU Dependency:** Avoid requiring a dedicated GPU or a GPU-based 3D rendering pipeline.
3. **Memory Efficiency:** Keep memory consumption under control.
4. **Modular Architecture:** Separate rendering, geometry, mathematics, animation, and editor systems.
5. **Local-First Development:** Keep the application and its development workflow independent of cloud services.

## Long-Term Vision

The long-term goal is to develop a capable 3D modeling and animation environment with an efficient rendering engine, interactive editing tools, and a complete animation workflow.

The project is inspired by the idea of making 3D creation possible on a wider range of hardware, including systems with limited graphics capabilities.

---

**CPUStudio3D — Creating 3D worlds, powered by the CPU.**

*Status: Early Development | Version: 0.1.0*
