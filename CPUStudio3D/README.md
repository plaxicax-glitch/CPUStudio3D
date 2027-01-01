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
