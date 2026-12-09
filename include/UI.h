#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "Camera.h"
#include "SolarSystem.h"

class UI {
public:
    void init(GLFWwindow* window);
    void shutdown();
    void render(SolarSystem& system, float& elapsedDays,
                int& selectedIndex, bool& paused, float& speed,
                bool& orbitsVisible, bool& lightingEnabled,
                bool& texturesEnabled, bool& followCamera,
                bool& tourEnabled, bool& sizeView,
                bool& orthographic, bool& resetRequested);
};
