// Solar Explorer 3D - Milestone 1: window, camera, and a lit sphere.
//
// A Sun in the middle and one test planet that orbits it and spins, lit by the Sun.

#include <glad/gl.h>
#include <GLFW/glfw3.h>

#include <glm/glm.hpp>

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <exception>
#include <cmath>

#include "Camera.h"
#include "Renderer.h"
#include "SolarSystem.h"
#include "UI.h"
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>

// Everything the GLFW callbacks need to share.
struct App {
    Camera camera;
    bool paused = false;
    float speed = 1.0f;  // simulation speed multiplier
    bool leftDown = false, rightDown = false;
    double lastX = 0, lastY = 0;
    int selectedIndex = -1;
    bool orbitsVisible = true;
    bool lightingEnabled = true;
    bool texturesEnabled = true;
    bool followCamera = false;
    bool tourEnabled = false;
    bool sizeView = false;
    bool orthographic = false;
    float elapsedDays = 0.0f;
};

static void onFramebufferSize(GLFWwindow*, int w, int h) { glViewport(0, 0, w, h); }

static void onKey(GLFWwindow* win, int key, int scancode, int action, int mods) {
    ImGui_ImplGlfw_KeyCallback(win, key, scancode, action, mods);
    auto* app = static_cast<App*>(glfwGetWindowUserPointer(win));
    if (action != GLFW_PRESS || ImGui::GetIO().WantCaptureKeyboard) return;
    switch (key) {
        case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(win, GLFW_TRUE); break;
        case GLFW_KEY_SPACE: app->paused = !app->paused; break;
        case GLFW_KEY_R: app->camera.reset(); app->speed = 1.0f; app->selectedIndex = -1; app->followCamera = false; app->paused = false; app->elapsedDays = 0.0f; app->tourEnabled = false; app->sizeView = false; app->orthographic = false; break;
        case GLFW_KEY_O: app->orbitsVisible = !app->orbitsVisible; break;
        case GLFW_KEY_L: app->lightingEnabled = !app->lightingEnabled; break;
        case GLFW_KEY_T: app->texturesEnabled = !app->texturesEnabled; break;
        case GLFW_KEY_F: app->followCamera = !app->followCamera; break;
        case GLFW_KEY_G: app->tourEnabled = !app->tourEnabled; break;
        case GLFW_KEY_C: app->sizeView = !app->sizeView; break;
        case GLFW_KEY_P: app->orthographic = !app->orthographic; break;
        case GLFW_KEY_1: app->selectedIndex = 1; app->followCamera = true; break;
        case GLFW_KEY_2: app->selectedIndex = 2; app->followCamera = true; break;
        case GLFW_KEY_3: app->selectedIndex = 3; app->followCamera = true; break;
        case GLFW_KEY_4: app->selectedIndex = 4; app->followCamera = true; break;
        case GLFW_KEY_5: app->selectedIndex = 5; app->followCamera = true; break;
        case GLFW_KEY_6: app->selectedIndex = 6; app->followCamera = true; break;
        case GLFW_KEY_7: app->selectedIndex = 7; app->followCamera = true; break;
        case GLFW_KEY_8: app->selectedIndex = 8; app->followCamera = true; break;
        case GLFW_KEY_EQUAL:
        case GLFW_KEY_KP_ADD: app->speed = glm::min(app->speed * 1.5f, 64.0f); break;
        case GLFW_KEY_MINUS:
        case GLFW_KEY_KP_SUBTRACT: app->speed = glm::max(app->speed / 1.5f, 0.05f); break;
        default: break;
    }
}

static void onMouseButton(GLFWwindow* win, int button, int action, int mods) {
    ImGui_ImplGlfw_MouseButtonCallback(win, button, action, mods);
    auto* app = static_cast<App*>(glfwGetWindowUserPointer(win));
    const bool down = (action == GLFW_PRESS);
    if (button == GLFW_MOUSE_BUTTON_LEFT) app->leftDown = down;
    if (button == GLFW_MOUSE_BUTTON_RIGHT) app->rightDown = down;
    glfwGetCursorPos(win, &app->lastX, &app->lastY);
}

static void onCursor(GLFWwindow* win, double x, double y) {
    auto* app = static_cast<App*>(glfwGetWindowUserPointer(win));
    const float dx = (float)(x - app->lastX);
    const float dy = (float)(y - app->lastY);
    app->lastX = x;
    app->lastY = y;
    if (!ImGui::GetIO().WantCaptureMouse) {
        if (app->leftDown) app->camera.rotate(-dx, dy);
        if (app->rightDown) app->camera.pan(dx, dy);
    }
}

static void onScroll(GLFWwindow* win, double xoffset, double yoffset) {
    ImGui_ImplGlfw_ScrollCallback(win, xoffset, yoffset);
    if (!ImGui::GetIO().WantCaptureMouse)
        static_cast<App*>(glfwGetWindowUserPointer(win))->camera.zoom((float)yoffset);
}

int main(int argc, char** argv) {
    // Optional: --frames N closes the window after N frames (used for automatic tests).
    // Optional: --distance D starts the camera closer or farther (also for tests).
    int maxFrames = -1;
    float startDistance = -1.0f;
    for (int i = 1; i + 1 < argc; ++i) {
        if (!std::strcmp(argv[i], "--frames")) maxFrames = std::atoi(argv[i + 1]);
        if (!std::strcmp(argv[i], "--distance")) startDistance = (float)std::atof(argv[i + 1]);
    }

    if (!glfwInit()) {
        std::fprintf(stderr, "Could not start GLFW.\n");
        return 1;
    }
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GLFW_TRUE);
#endif
    glfwWindowHint(GLFW_SAMPLES, 4);

    GLFWwindow* window = glfwCreateWindow(1280, 720, "Solar Explorer 3D", nullptr, nullptr);
    if (!window) {
        std::fprintf(stderr,
                     "Could not create an OpenGL 3.3 window. Update your graphics driver.\n");
        glfwTerminate();
        return 1;
    }
    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);

    if (!gladLoadGL((GLADloadfunc)glfwGetProcAddress)) {
        std::fprintf(stderr, "Could not load OpenGL functions.\n");
        return 1;
    }
    std::printf("OpenGL %s on %s\n", glGetString(GL_VERSION), glGetString(GL_RENDERER));

    App app;
    if (startDistance > 0.0f) app.camera.distance = startDistance;
    UI ui;
    ui.init(window);
    glfwSetWindowUserPointer(window, &app);
    glfwSetFramebufferSizeCallback(window, onFramebufferSize);
    glfwSetKeyCallback(window, onKey);
    glfwSetMouseButtonCallback(window, onMouseButton);
    glfwSetCursorPosCallback(window, onCursor);
    glfwSetScrollCallback(window, onScroll);

    try {
        Renderer renderer;
        renderer.init();
        SolarSystem system;

        double lastTime = glfwGetTime();
        int frame = 0;

        while (!glfwWindowShouldClose(window)) {
            // Delta time: motion depends on seconds, not on how fast the computer is.
            const double now = glfwGetTime();
            const float dt = (float)(now - lastTime);
            lastTime = now;

            // 1. Update the simulation.
            if (!app.paused) {
                system.update(dt * app.speed);
                app.elapsedDays += dt * app.speed / 360.0f;
            }

            if (app.selectedIndex >= 0 && app.selectedIndex < (int)system.bodies.size()) {
                const glm::vec3 selectedPos = system.position(app.selectedIndex);
                if (app.followCamera)
                    app.camera.moveToward(selectedPos, 8.0f + system.bodies[app.selectedIndex].radius * 4.0f, dt);
            }

            if (app.tourEnabled && !app.paused) {
                const int count = 8;
                const int tourIndex = 1 + (int)std::floor(app.elapsedDays / 5.0f) % count;
                if (app.selectedIndex != tourIndex) {
                    app.selectedIndex = tourIndex;
                    app.followCamera = true;
                }
            }

            if (app.sizeView) {
                app.followCamera = false;
                app.camera.moveToward(glm::vec3(0.0f), 58.0f, dt);
            }

            app.camera.orthographic = app.orthographic;

            // 2. Draw it.
            int fbw, fbh;
            glfwGetFramebufferSize(window, &fbw, &fbh);
            const float aspect = fbh > 0 ? (float)fbw / (float)fbh : 1.0f;
            renderer.setOrbitsVisible(app.orbitsVisible);
            renderer.setLightingEnabled(app.lightingEnabled);
            renderer.setTexturesEnabled(app.texturesEnabled);
            renderer.setSizeView(app.sizeView);
            renderer.render(system, app.camera, aspect);

            ui.render(system, app.elapsedDays, app.selectedIndex, app.paused,
                      app.speed, app.orbitsVisible, app.lightingEnabled,
                      app.texturesEnabled, app.followCamera, app.tourEnabled,
                      app.sizeView, app.orthographic);

            glfwSwapBuffers(window);
            glfwPollEvents();

            if (maxFrames > 0 && ++frame >= maxFrames) break;
        }

        renderer.shutdown();
        ui.shutdown();
    } catch (const std::exception& e) {
        std::fprintf(stderr, "Error: %s\n", e.what());
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    return 0;
}
