#include "SolarSystem.h"

#include <glm/gtc/matrix_transform.hpp>

SolarSystem::SolarSystem() {
    // Sizes and distances are deliberately scaled for visibility, not astronomical accuracy.

    Planet sun;
    sun.name = "Sun";
    sun.color = {1.0f, 0.72f, 0.25f};
    sun.radius = 3.0f;
    sun.spinSpeed = 0.05f;
    sun.emissive = true;
    sun.texture = "textures/2k_sun.jpg";
    sun.diameterKm = 1392700.0f;
    sun.description = "The star at the center of our solar system.";
    bodies.push_back(sun);
    sunIndex = 0;

    auto planet = [](const char* name, glm::vec3 color, float radius, float orbit,
                     float orbitSpeed, float spinSpeed, float tilt, float initial,
                     float diameter, float distance, float year, float day, int moons,
                     const char* description) {
        Planet p;
        p.name = name;
        p.color = color;
        p.radius = radius;
        p.orbitRadius = orbit;
        p.orbitSpeed = orbitSpeed;
        p.spinSpeed = spinSpeed;
        p.axialTilt = tilt;
        p.initialAngle = initial;
        p.parent = 0;
        p.diameterKm = diameter;
        p.distanceMillionKm = distance;
        p.orbitalPeriodDays = year;
        p.rotationPeriodHours = day;
        p.moonCount = moons;
        p.description = description;
        return p;
    };

    bodies.push_back(planet("Mercury", {0.72f,0.68f,0.62f}, 0.55f, 6.0f, 1.55f, 0.18f, 0.03f, 0.4f,
        4879.0f,57.9f,87.97f,1407.6f,0,"The smallest planet and the closest planet to the Sun."));
    bodies.push_back(planet("Venus", {0.95f,0.72f,0.38f}, 0.95f, 8.5f, 1.16f, -0.06f, 177.4f, 1.8f,
        12104.0f,108.2f,224.7f,-5832.5f,0,"A rocky planet with a dense atmosphere and retrograde rotation."));
    bodies.push_back(planet("Earth", {0.25f,0.50f,0.95f}, 1.2f, 11.0f, 0.40f, 2.0f, 23.4f, 2.8f,
        12742.0f,149.6f,365.25f,23.93f,1,"Our ocean world and the only known planet with life."));
    bodies.push_back(planet("Mars", {0.85f,0.28f,0.14f}, 0.75f, 14.0f, 0.32f, 1.95f, 25.2f, 4.0f,
        6779.0f,227.9f,687.0f,24.62f,2,"A cold desert world with iron-rich red soil and two small moons."));
    bodies.push_back(planet("Jupiter", {0.78f,0.62f,0.48f}, 2.0f, 18.5f, 0.18f, 4.2f, 3.1f, 5.1f,
        139820.0f,778.5f,4332.6f,9.93f,95,"The largest planet, a rapidly rotating gas giant with prominent storms."));
    bodies.push_back(planet("Saturn", {0.92f,0.78f,0.48f}, 1.65f, 24.0f, 0.13f, 3.8f, 26.7f, 0.9f,
        116460.0f,1434.0f,10759.0f,10.7f,146,"A gas giant encircled by a wide system of icy rings."));
    bodies.push_back(planet("Uranus", {0.48f,0.78f,0.85f}, 1.25f, 29.5f, 0.095f, -2.2f, 97.8f, 3.3f,
        50724.0f,2871.0f,30687.0f,-17.24f,28,"An ice giant rotating nearly on its side."));
    bodies.push_back(planet("Neptune", {0.20f,0.38f,0.92f}, 1.22f, 35.0f, 0.075f, 2.0f, 28.3f, 5.7f,
        49244.0f,4495.1f,60190.0f,16.11f,16,"A distant blue ice giant with the fastest winds in the solar system."));

    Planet& saturn = bodies[6];
    saturn.ring = true;
    saturn.ringInner = 2.05f;
    saturn.ringOuter = 3.25f;

    Planet moon;
    moon.name = "Moon";
    moon.color = {0.65f, 0.65f, 0.68f};
    moon.radius = 0.35f;
    moon.orbitRadius = 2.3f;
    moon.orbitSpeed = 2.2f;
    moon.spinSpeed = 0.3f;
    moon.axialTilt = 6.7f;
    moon.initialAngle = 1.2f;
    moon.parent = 3;
    moon.diameterKm = 3474.8f;
    moon.distanceMillionKm = 0.384f;
    moon.orbitalPeriodDays = 27.32f;
    moon.rotationPeriodHours = 655.7f;
    moon.description = "Earth's natural satellite and the Moon of the solar system.";
    moon.texture = "textures/2k_moon.jpg";
    bodies.push_back(moon);

    auto addMoon = [this](const char* name, int parent, float radius, float distance,
                          float speed, glm::vec3 color, const char* description) {
        Planet satellite;
        satellite.name = name;
        satellite.parent = parent;
        satellite.radius = radius;
        satellite.orbitRadius = distance;
        satellite.orbitSpeed = speed;
        satellite.spinSpeed = speed * 0.1f;
        satellite.color = color;
        satellite.initialAngle = static_cast<float>(bodies.size()) * 1.73f;
        satellite.description = description;
        bodies.push_back(satellite);
    };
    addMoon("Phobos", 4, 0.12f, 1.25f, 3.2f, {0.50f, 0.46f, 0.42f},
            "The larger and closer of Mars' two small moons.");
    addMoon("Deimos", 4, 0.09f, 1.75f, 1.7f, {0.62f, 0.58f, 0.52f},
            "The smaller outer moon of Mars.");
    addMoon("Io", 5, 0.28f, 2.8f, 1.9f, {0.92f, 0.78f, 0.42f},
            "A volcanically active moon of Jupiter.");
    addMoon("Europa", 5, 0.23f, 3.45f, 1.3f, {0.72f, 0.68f, 0.58f},
            "An icy moon of Jupiter with a likely subsurface ocean.");
    addMoon("Ganymede", 5, 0.38f, 4.2f, 0.9f, {0.55f, 0.52f, 0.48f},
            "The largest moon in the solar system.");
    addMoon("Callisto", 5, 0.34f, 5.0f, 0.65f, {0.42f, 0.39f, 0.36f},
            "A heavily cratered outer moon of Jupiter.");
    addMoon("Titan", 6, 0.34f, 3.2f, 0.75f, {0.86f, 0.62f, 0.34f},
            "Saturn's largest moon, with lakes of liquid hydrocarbons.");
    addMoon("Triton", 8, 0.26f, 2.8f, -0.65f, {0.68f, 0.73f, 0.78f},
            "Neptune's large moon, moving in a retrograde orbit.");

    for (auto& body : bodies) {
        if (body.name == "Mercury") body.texture = "textures/2k_mercury.jpg";
        else if (body.name == "Venus") body.texture = "textures/2k_venus_surface.jpg";
        else if (body.name == "Earth") {
            body.texture = "textures/2k_earth_daymap.jpg";
            body.cloudTexture = "textures/2k_earth_clouds.jpg";
        } else if (body.name == "Mars") body.texture = "textures/2k_mars.jpg";
        else if (body.name == "Jupiter") body.texture = "textures/2k_jupiter.jpg";
        else if (body.name == "Saturn") body.texture = "textures/2k_saturn.jpg";
        else if (body.name == "Uranus") body.texture = "textures/2k_uranus.jpg";
        else if (body.name == "Neptune") body.texture = "textures/2k_neptune.jpg";
    }

    for (auto& b : bodies) b.orbitAngle = b.initialAngle;
    initialBodies_ = bodies;
}

void SolarSystem::update(float dt) {
    comet.update(dt);
    for (auto& b : bodies) {
        b.orbitAngle += b.orbitSpeed * dt;
        b.spinAngle += b.spinSpeed * dt;
    }
}

void SolarSystem::reset() {
    displayScale = 1.0f;
    bodies = initialBodies_;
    for (auto& body : bodies) {
        body.orbitAngle = body.initialAngle;
        body.spinAngle = 0.0f;
    }
    comet.reset();
}

int SolarSystem::addWorkshopPlanet() {
    const int workshopCount = static_cast<int>(bodies.size()) - 18;
    const float hue = static_cast<float>((workshopCount * 47 + 29) % 100) / 100.0f;
    Planet custom;
    custom.name = "Workshop Planet " + std::to_string(workshopCount + 1);
    custom.color = glm::vec3(0.35f + 0.6f * hue,
                             0.35f + 0.6f * (1.0f - hue),
                             0.75f - 0.4f * hue);
    custom.radius = 0.8f;
    custom.orbitRadius = 40.0f + workshopCount * 2.5f;
    custom.orbitSpeed = 0.06f;
    custom.spinSpeed = 0.8f;
    custom.initialAngle = static_cast<float>(workshopCount) * 1.17f;
    custom.parent = sunIndex;
    custom.description = "A procedurally configured workshop planet. Adjust its appearance and orbit in the labs.";
    custom.customColor = true;
    custom.orbitAngle = custom.initialAngle;
    bodies.push_back(custom);
    return static_cast<int>(bodies.size()) - 1;
}

glm::mat4 SolarSystem::frame(int index) const {
    const Planet& p = bodies[index];
    glm::mat4 m = (p.parent >= 0) ? frame(p.parent)
                                  : glm::scale(glm::mat4(1.0f), glm::vec3(displayScale));
    m = glm::rotate(m, glm::radians(p.orbitInclination), glm::vec3(1, 0, 0));
    const float e = glm::clamp(p.eccentricity, 0.0f, 0.8f);
    const float x = p.orbitRadius * (std::cos(p.orbitAngle) - e);
    const float z = p.orbitRadius * std::sqrt(1.0f - e * e) * std::sin(p.orbitAngle);
    m = glm::translate(m, glm::vec3(x, 0, z));
    return m;
}

glm::mat4 SolarSystem::model(int index) const {
    const Planet& p = bodies[index];
    glm::mat4 m = frame(index);
    // Tilt and spin are applied after the frame, so they affect only this body.
    // That is why the Moon is carried around by Earth but does not inherit Earth's spin.
    m = glm::rotate(m, glm::radians(p.axialTilt), glm::vec3(0, 0, 1));
    m = glm::rotate(m, p.spinAngle, glm::vec3(0, 1, 0));
    m = glm::scale(m, glm::vec3(p.radius));
    return m;
}

glm::vec3 SolarSystem::position(int index) const {
    return glm::vec3(frame(index)[3]);
}
