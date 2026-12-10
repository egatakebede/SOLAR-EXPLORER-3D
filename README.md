# Solar Explorer 3D

An interactive 3D solar system in C++17 and OpenGL 3.3 (core profile, GLSL shaders).
Libraries: GLFW, GLM, GLAD, Dear ImGui, and stb_image.

## Current implementation

- Window, orbit camera, all eight planets, the Sun, Moon, Saturn's ring and a star field.
- Axial tilts and retrograde spin are implemented; the Moon follows Earth hierarchically.
- Textured Sun, planets, Moon, Earth cloud layer, and Saturn ring, with optional Earth city lights and post-process bloom. Texture attribution/license: `assets/textures/CREDITS.txt`.
- Click planets or choose them from the list; information panels and scene controls are available on launch.
- Orbit controls include radius, eccentricity, inclination, and speed. Additional moons, asteroid belt, labels, display scaling, simulation time reversal, tour, quiz, eclipse diagnostics, and planet workshop are included.
- F12 saves a PNG screenshot to `screenshots/`. Graphics lab provides wireframe, separate ambient/diffuse/specular controls, city lights, and bloom.
- The planet workshop can create procedural planets, set custom surface colors, and adjust visual radius. Eclipse Lab shows solar and lunar shadow effects when bodies align, alongside approximate alignment diagnostics.
- Scene sizes/distances and orbit rates are visualization controls; this is not a scale-accurate ephemeris.

## Controls

| Input | Action |
|---|---|
| Left mouse drag | Rotate camera |
| Right mouse drag | Pan |
| Scroll wheel | Zoom |
| Click a body | Select it and follow it |
| Space | Pause / resume |
| + / - | Speed up / slow down |
| V | Reverse simulation time |
| R | Reset simulation, camera and speed |
| 1–8 | Select Mercury through Neptune and start follow mode |
| O | Toggle orbit paths |
| L | Toggle lighting |
| T | Toggle surface textures |
| F | Toggle follow-camera |
| G | Toggle guided tour |
| C | Toggle size-comparison view |
| P | Toggle orthographic/perspective projection |
| F12 | Save screenshot |
| Esc | Quit |

## Build on Linux (Ubuntu / Debian)

Install the tools once:

```
sudo apt install build-essential cmake git libx11-dev libxrandr-dev libxinerama-dev libxcursor-dev libxi-dev libgl1-mesa-dev
```

The first configure downloads GLFW, GLM, Dear ImGui, and stb_image, so it needs internet.

Build and run:

```
cmake -S . -B build -DCMAKE_BUILD_TYPE=Release
cmake --build build -j4
./build/SolarExplorer3D
```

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
CMakeLists.txt        build setup; downloads GLFW, GLM, Dear ImGui, and stb
third_party/glad/     generated OpenGL 3.3 core loader
assets/shaders/       GLSL shaders (copied next to the executable on build)
assets/textures/      CC BY 4.0 Solar System Scope image textures
include/ and src/     C++ code
```

## Computer Graphics Concepts Demonstrated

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

## Pro<img width="1920" height="1080" alt="image" src="https://github.com/user-attachments/assets/c86b8ad2-1d33-48fb-b18f-8cd2ac944b95" />
ject Scope

The simulation uses visually scaled planetary sizes and orbital distances to ensure that celestial bodies remain visible and understandable.

The primary focus is demonstrating Computer Graphics concepts through an interactive educational application rather than reproducing the exact physical scale of the solar system.

The eclipse lab presents alignment diagnostics rather than physically accurate shadow rendering.

## References

- [OpenGL Documentation](https://www.opengl.org/documentation/)
- [FreeGLUT Documentation](https://freeglut.sourceforge.net/)
- [LearnOpenGL](https://learnopengl.com/)
- [NASA Solar System Exploration](https://science.nasa.gov/solar-system/)
- [Solar System Scope – Planetary Textures](https://solarsystemscope.com/textures/)

External code and visual assets are acknowledged according to their respective licenses.

## Troubleshooting

**Solar Explorer 3D — Explore the Solar System in Three Dimensions.** 🌍🪐
