#pragma once
#include <glm/glm.hpp>
#include <string>

// One celestial body: the Sun, a planet, or a moon.
// Data and animation state only. Nothing here draws anything.
struct Planet {
    std::string name;
    glm::vec3 color{1.0f};

    float radius = 1.0f;       // drawn size in scene units (not to real scale)
    float orbitRadius = 0.0f;  // distance from its parent (0 for the Sun)
    float orbitSpeed = 0.0f;   // radians per simulated second
    float eccentricity = 0.0f;
    float orbitInclination = 0.0f;
    float spinSpeed = 0.0f;    // radians per simulated second (negative = spins backwards)
    float axialTilt = 0.0f;    // degrees
    float initialAngle = 0.0f; // radians, where on its orbit it starts

    int parent = -1;           // index of the body it orbits; -1 means the world origin
    bool emissive = false;     // true for the Sun: draws bright and is the light source
    bool ring = false;         // true for Saturn's ring
    float ringInner = 0.0f;
    float ringOuter = 0.0f;
    std::string texture;
    std::string cloudTexture;
    bool customColor = false;

    std::string description;
    float diameterKm = 0.0f;
    float distanceMillionKm = 0.0f;
    float orbitalPeriodDays = 0.0f;
    float rotationPeriodHours = 0.0f;
    int moonCount = 0;

    // Animation state, changed by SolarSystem::update().
    float orbitAngle = 0.0f;
    float spinAngle = 0.0f;
};
