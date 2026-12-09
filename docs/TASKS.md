# Task division

Team size is not confirmed yet. This is a split for 4 people. With 3 people merge D into A and C; with 2 people, B+C and A+D.
Each person owns different files, so merges stay clean. Everyone must be able to explain their own part in the presentation.

## Rules

- One Git branch per person (`feature/<name>`), merge into `main` through a pull request that someone else reads.
- Build on both Windows and Linux before merging.
- Do not edit another person's files without telling them. Shared files (`CMakeLists.txt`, `main.cpp`) are changed in small separate commits.

## A: Rendering and shaders

Files: `Renderer.*`, `Shader.*`, `Mesh.*`, `assets/shaders/*`, new `Texture.*`

1. Texture loading with stb_image, textured planets (replace the checker)
2. Saturn's ring mesh, star background, orbit lines
3. Earth clouds and atmosphere glow
4. Later: bloom, wireframe and flat-shading toggles

## B: Simulation and orbits

Files: `Planet.h`, `SolarSystem.*`, new `Comet.*`

1. Add the other seven planets (Mercury, Venus, Mars, Jupiter, Saturn, Uranus, Neptune). A parent must come before its child in the list.
2. Axial tilt and spin direction (Venus backwards, Uranus on its side)
3. Date counter, time speed and reverse
4. Later: elliptical and tilted orbits, Bézier comet, Orbit Lab logic

## C: Camera and interaction

Files: `Camera.*`, `main.cpp` input code, new `Picking.*`, `Tour.*`

1. Smooth fly-to with number keys
2. Follow camera, planet picking with the mouse
3. Guided tour, size comparison view
4. Later: graphics lab mode keys

## D: Interface, integration, QA

Files: new `UI.*` (Dear ImGui), `README.md`, `docs/`, tests

1. Add Dear ImGui and a first panel: planet list on the left, information on the right, controls at the bottom
2. Planet information data (name, size, distance, facts)
3. Test plan, screenshots, bug list
4. Release zip or installer, report and slides

## Order

1. Milestone 1 (done): window, camera, Sun, Earth, Moon
2. Milestone 2: all planets moving (B) plus textures (A)
3. Milestone 3: rings, stars, orbit lines, lighting polish (A), fly-to (C)
4. Milestone 4: UI panels and information (D), picking (C)
5. Milestone 5: comet, Orbit Lab, clouds and atmosphere
6. Milestone 6: testing, report, release. P2 features only if time is left.
