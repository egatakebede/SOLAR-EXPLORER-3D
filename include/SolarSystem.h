#pragma once
#include <glm/glm.hpp>
#include <vector>

#include "Planet.h"
#include "Comet.h"

// Owns every body and moves them. Knows nothing about OpenGL.
class SolarSystem {
public:
    SolarSystem();

    // Advance the simulation by dt simulated seconds.
    void update(float dt);
    void reset();
    int addWorkshopPlanet();

    // Where a body sits in the world, without its own tilt, spin or size.
    // A moon's frame is built on top of its parent's frame; this is the
    // parent-and-child matrix chain that makes the Moon follow Earth.
    glm::mat4 frame(int index) const;

    // The full model matrix used to draw a body (frame * tilt * spin * scale).
    glm::mat4 model(int index) const;

    glm::vec3 position(int index) const;

    std::vector<Planet> bodies;
    Comet comet;
    int sunIndex = 0;
    float displayScale = 1.0f;

private:
    std::vector<Planet> initialBodies_;
};
