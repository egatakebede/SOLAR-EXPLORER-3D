# ☀️ SOLAR-EXPLORER-3D

### Interactive 3D Solar System Simulation Using C++ and OpenGL

**Solar Explorer 3D** is an interactive 3D solar system simulation developed using C++ and Classic OpenGL with FreeGLUT. The project aims to demonstrate the structure and movement of celestial bodies through a three-dimensional environment.

Users will be able to explore the Sun, eight planets, and selected natural satellites while observing their rotation, revolution, and orbital relationships.

The project is developed as a Computer Graphics mini project to demonstrate practical applications of 3D modeling, geometric transformations, hierarchical modeling, lighting, texture mapping, animation, and user interaction.

---

## 🚀 Project Objectives

- Visualize the Sun and all eight planets in a 3D environment.
- Demonstrate planetary rotation and revolution.
- Simulate the Moon orbiting Earth using hierarchical transformations.
- Apply 3D geometric transformations.
- Implement perspective projection and camera movement.
- Demonstrate lighting and material properties.
- Apply texture mapping to celestial bodies.
- Provide interactive controls for exploring the simulation.
- Demonstrate fundamental Computer Graphics concepts using OpenGL.

## ✨ Planned Features

### 1. Solar System Visualization
- Sun and all eight planets.
- Earth's Moon.
- Individual planetary sizes and orbital distances.
- Saturn's rings.
- Star-filled background.

### 2. Planetary Animation
- Axial rotation of planets.
- Revolution around the Sun.
- Moon orbiting Earth.
- Independent orbital and rotation speeds.
- Adjustable simulation speed.
- Pause and resume animation.

### 3. 3D Graphics and Rendering
- 3D sphere modeling.
- Geometric transformations.
- Hierarchical transformations.
- Perspective projection.
- Depth testing.
- Lighting and materials.
- Planetary texture mapping.
- Double-buffered animation.

### 4. Interactive Controls
- Camera rotation.
- Zoom in and zoom out.
- Camera panning.
- Planet selection.
- Planet information display.
- Orbit path visibility controls.
- Simulation speed adjustment.

### 5. Educational Information
When selecting a planet, users will be able to explore information such as:
- Planet name.
- Diameter.
- Distance from the Sun.
- Orbital period.
- Rotation period.
- Average temperature.
- Natural satellites.
- General description.

---

## 🛠️ Technologies Used

| Technology | Purpose |
|---|---|
| C++17 | Main programming language |
| OpenGL | 3D graphics rendering |
| FreeGLUT | Window management and input handling |
| GLU | Perspective projection and camera utilities |
| stb_image | Texture loading (optional) |
| CMake | Build configuration |
| Git & GitHub | Version control and collaboration |

**Rendering approach:** Classic OpenGL fixed-function pipeline.

## 💻 System Requirements

### Hardware
- Dual-core processor or better.
- Minimum 4 GB RAM recommended.
- Graphics hardware supporting OpenGL.
- Sufficient storage for source code and textures.

### Software
- Ubuntu/Linux, Windows, or another compatible operating system.
- C++ compiler supporting C++17.
- OpenGL development libraries.
- FreeGLUT.
- CMake.
- Git.

---

## ⚙️ Installation and Setup

### 1. Clone the Repository

```bash
git clone https://github.com/egatakebede/SOLAR-EXPLORER-3D.git

cd SOLAR-EXPLORER-3D
```

Replace `YOUR-USERNAME` with the actual GitHub username.

### 2. Install Dependencies (Ubuntu)

```bash
sudo apt update

sudo apt install \
    build-essential \
    cmake \
    git \
    freeglut3-dev \
    libgl1-mesa-dev \
    libglu1-mesa-dev
```

### 3. Build the Project

```bash
cmake -S . -B build
```

```bash
cmake --build build
```

### 4. Run the Application

```bash
./build/SolarExplorer3D
```

*Note: These commands assume the project has a configured CMakeLists.txt and the executable uses this name.*

---

## 📁 Project Structure

```text
SolarExplorer3D/
│
├── CMakeLists.txt
├── README.md
├── .gitignore
│
├── assets/
│   ├── textures/
│   └── fonts/
│
├── include/
│   ├── Planet.h
│   ├── SolarSystem.h
│   ├── Renderer.h
│   ├── Camera.h
│   ├── Controls.h
│   ├── TextureManager.h
│   └── UI.h
│
├── src/
│   ├── main.cpp
│   ├── Planet.cpp
│   ├── SolarSystem.cpp
│   ├── Renderer.cpp
│   ├── Camera.cpp
│   ├── Controls.cpp
│   ├── TextureManager.cpp
│   └── UI.cpp
│
├── screenshots/
│
└── docs/
    ├── diagrams/
    └── report/
```

### Main Components

| Component | Description |
|---|---|
| Planet | Manages celestial body properties and movement. |
| SolarSystem | Manages planets, satellites, and orbital relationships. |
| Renderer | Handles 3D object rendering and lighting. |
| Camera | Controls the viewing position and orientation. |
| Controls | Handles keyboard and mouse interactions. |
| TextureManager | Manages planetary textures. |
| UI | Displays planetary information and interface elements. |

---

## 🎮 Keyboard Controls

The following controls are proposed for the application:

| Key / Input | Action |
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

---

## 👥 Team Members

**Project Team:** [Add team name]

| No. | Name | Responsibility |
|---|---|---|
| 1 | [Member Name] | [Responsibility] |
| 2 | [Member Name] | [Responsibility] |
| 3 | [Member Name] | [Responsibility] |
| 4 | [Member Name] | [Responsibility] |

---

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

---

**Solar Explorer 3D — Explore the Solar System in Three Dimensions.** 🌍🪐