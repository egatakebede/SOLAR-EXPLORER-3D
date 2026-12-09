# Solar Explorer 3D

An interactive 3D solar system in C++17 and OpenGL 3.3 (core profile, GLSL shaders).
Libraries: GLFW (window and input), GLM (math), GLAD (OpenGL loader). Dear ImGui and stb_image are planned for later milestones.

## Current state (Milestone 1)

- Window, orbit camera, all eight planets, the Sun, Moon, Saturn's ring and a star field.
- Axial tilts and retrograde spin are implemented; the Moon follows Earth hierarchically.
- Dear ImGui panels provide selection, planet information, orbit controls and simulation controls.
- Includes orbit paths, guided tour, follow-camera, size-comparison toggle, orthographic view and a Bézier comet.
- Procedural checker/cloud surfaces are used until licensed planetary textures are added.

## Controls

| Input | Action |
|---|---|
| Left mouse drag | Rotate camera |
| Right mouse drag | Pan |
| Scroll wheel | Zoom |
| Space | Pause / resume |
| + / - | Speed up / slow down |
| R | Reset camera and speed |
| 1–8 | Select Mercury through Neptune and start follow mode |
| O | Toggle orbit paths |
| L | Toggle lighting |
| T | Toggle procedural textures/checker pattern |
| F | Toggle follow-camera |
| G | Toggle guided tour |
| C | Toggle size-comparison view |
| P | Toggle orthographic/perspective projection |
| Esc | Quit |

## Build on Linux (Ubuntu / Debian)

Install the tools once:

```
sudo apt install build-essential cmake git libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev
```

Build and run:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4
./build/SolarExplorer3D
```

The first configure downloads GLFW and GLM, so it needs internet.

## Build on Windows (Visual Studio 2022)

1. Install Visual Studio 2022 with the "Desktop development with C++" workload (it includes CMake), and Git.
2. Open a "x64 Native Tools Command Prompt for VS 2022" in the project folder and run:

```
cmake -S . -B build
cmake --build build --config Release
build\Release\SolarExplorer3D.exe
```

## Build on Windows (MinGW)

```
cmake -S . -B build -G "MinGW Makefiles" -DCMAKE_BUILD_TYPE=Release
cmake --build build
build\SolarExplorer3D.exe
```

## Project layout

```
CMakeLists.txt        build setup, downloads GLFW and GLM
third_party/glad/     generated OpenGL 3.3 core loader
assets/shaders/       GLSL shaders (copied next to the executable on build)
include/ and src/     C++ code
docs/TASKS.md         who owns what
```

| File | Responsibility |
|---|---|
| `main.cpp` | window, input callbacks, main loop |
| `Camera` | orbit camera, view and projection matrices |
| `Shader`, `Mesh` | shader loading, sphere mesh |
| `Planet.h`, `SolarSystem` | body data, orbit update, parent-child transforms |
| `Renderer` | draws the scene |

## Troubleshooting

- "Failed to find wayland-scanner": the build uses X11 by default, so pull the latest `CMakeLists.txt`. Wayland desktops still work through XWayland.
- Black window or shader errors: your graphics driver must support OpenGL 3.3. Update the driver.
- Shaders not found: run the program from the build folder, or rebuild so `assets/` is copied.
