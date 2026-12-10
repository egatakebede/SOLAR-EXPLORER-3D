#pragma once

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include "AppState.h"
#include "SolarSystem.h"

#include <string>

class UI {
public:
    void init(GLFWwindow* window);
    void shutdown();
    void render(App& app, SolarSystem& system, float aspect);

private:
    int lastSelection_ = -1;
    std::string quizMessage_;
};
