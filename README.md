# Solar Explorer 3D

An interactive 3D solar system in C++17 and OpenGL 3.3 (core profile, GLSL shaders).
Libraries: GLFW (window and input), GLM (math), GLAD (OpenGL loader), and Dear ImGui (interface). Image-based planetary textures using stb_image are not implemented yet.

## Current implementation

- Window, orbit camera, all eight planets, the Sun, Moon, Saturn's ring and a star field.
- Axial tilts and retrograde spin are implemented; the Moon follows Earth hierarchically.
- The planet list and information panels open by default. The bottom panel contains simulation and scene controls.
- Planet selection, orbit visibility, lighting, pause/speed, follow-camera, guided tour, size comparison and orthographic view are interactive.
- Earth uses a procedural cloud pattern and atmosphere glow. Planets use a checker pattern; real image textures are not included.
- This is the currently implemented feature set, not every optional feature in the original proposal. Mouse picking, screenshots, quiz mode, bloom, eclipse lab, and several other optional features remain unimplemented.

## Controls

| Input | Action |
|---|---|
| Left mouse drag | Rotate camera |
| Right mouse drag | Pan |
| Scroll wheel | Zoom |
| Space | Pause / resume |
| + / - | Speed up / slow down |
| R | Reset simulation, camera and speed |
| 1–8 | Select Mercury through Neptune and start follow mode |
| O | Toggle orbit paths |
| L | Toggle lighting |
| T | Toggle the procedural checker pattern |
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

### 2. Install Dependencies (Ubuntu)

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
| `SPACE` | Pause / Resume simulation |
| `+` | Increase simulation speed |
| `-` | Decrease simulation speed |
| `R` | Reset simulation |
| `O` | Toggle orbital paths |
| `L` | Toggle lighting |
| `T` | Toggle textures |
| `1–8` | Select a planet |
| `F` | Toggle camera follow mode |
| Mouse Drag | Rotate camera |
| Mouse Wheel | Zoom in / out |
| `ESC` | Exit application |

*Final key bindings will be documented according to the implemented controls.*

---

## 📚 Computer Graphics Concepts Demonstrated

This project demonstrates the following fundamental concepts:

1. **3D Modeling:** Creating celestial bodies using geometric primitives.
2. **Translation:** Positioning planets at different orbital distances.
3. **Rotation:** Simulating planetary axial rotation and revolution.
4. **Scaling:** Representing celestial bodies with different visual sizes.
5. **Hierarchical Modeling:** Making the Moon orbit Earth while Earth orbits the Sun.
6. **Perspective Projection:** Creating a realistic 3D viewing experience.
7. **Lighting and Materials:** Simulating illumination from the Sun.
8. **Texture Mapping:** Applying surface textures to planetary models.
9. **Depth Testing:** Managing visibility and object positioning in 3D space.
10. **Animation:** Creating continuous movement through time-based updates.
11. **Double Buffering:** Providing smooth rendering.
12. **User Interaction:** Implementing keyboard and mouse controls.

## 🎯 Project Scope

The simulation uses visually scaled planetary sizes and orbital distances to ensure that celestial bodies remain visible and understandable.

The primary focus is demonstrating Computer Graphics concepts through an interactive educational application rather than reproducing the exact physical scale of the solar system.

Advanced features may be introduced as development progresses.

## 📖 References

- [OpenGL Documentation](https://www.opengl.org/documentation/)
- [FreeGLUT Documentation](https://freeglut.sourceforge.net/)
- [LearnOpenGL](https://learnopengl.com/)
- [NASA Solar System Exploration](https://science.nasa.gov/solar-system/)
- [Solar System Scope – Planetary Textures](https://solarsystemscope.com/textures/)

External code and visual assets will be acknowledged according to their respective licenses.

---

## 📌 Project Status

**Development Status:** Planning / Initial Development

This project is being developed as a group Computer Graphics mini project.

Further implementation details, screenshots, and documentation will be added as development progresses.

## Troubleshooting

**Solar Explorer 3D — Explore the Solar System in Three Dimensions.** 🌍🪐
