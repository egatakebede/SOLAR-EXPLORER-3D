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
#include <limits>

#include "Camera.h"
#include "Renderer.h"
#include "Screenshot.h"
#include "SolarSystem.h"
#include "UI.h"
#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <glm/gtc/matrix_transform.hpp>

static App* g_app = nullptr;

static void onFramebufferSize(GLFWwindow*, int w, int h) { glViewport(0, 0, w, h); }

static void onKey(GLFWwindow* win, int key, int scancode, int action, int mods) {
    ImGui_ImplGlfw_KeyCallback(win, key, scancode, action, mods);
    auto* app = g_app;
    if (!app) return;
    if (action != GLFW_PRESS) return;
    switch (key) {
        case GLFW_KEY_ESCAPE: glfwSetWindowShouldClose(win, GLFW_TRUE); break;
        case GLFW_KEY_SPACE: app->paused = !app->paused; break;
        case GLFW_KEY_R: app->resetRequested = true; break;
        case GLFW_KEY_O: app->orbitsVisible = !app->orbitsVisible; break;
        case GLFW_KEY_L: app->lightingEnabled = !app->lightingEnabled; break;
        case GLFW_KEY_T: app->texturesEnabled = !app->texturesEnabled; break;
        case GLFW_KEY_F: app->followCamera = !app->followCamera; break;
        case GLFW_KEY_G: app->tourEnabled = !app->tourEnabled; break;
        case GLFW_KEY_C: app->sizeView = !app->sizeView; break;
        case GLFW_KEY_P: app->orthographic = !app->orthographic; break;
        case GLFW_KEY_V: app->reverseTime = !app->reverseTime; break;
        case GLFW_KEY_F12: app->screenshotRequested = true; break;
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
    auto* app = g_app;
    if (!app) return;
    const bool down = (action == GLFW_PRESS);
    const bool captured = ImGui::GetIO().WantCaptureMouse;
    if (button == GLFW_MOUSE_BUTTON_LEFT) app->leftDown = down && !captured;
    if (button == GLFW_MOUSE_BUTTON_RIGHT) app->rightDown = down && !captured;
    double x = 0.0, y = 0.0;
    glfwGetCursorPos(win, &x, &y);
    app->lastX = x;
    app->lastY = y;
    if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_PRESS) {
        app->clickCandidate = !captured;
        app->pressX = x;
        app->pressY = y;
    } else if (button == GLFW_MOUSE_BUTTON_LEFT && action == GLFW_RELEASE) {
        const double dx = x - app->pressX;
        const double dy = y - app->pressY;
        if (app->clickCandidate && dx * dx + dy * dy < 25.0) {
            app->clickX = x;
            app->clickY = y;
            app->pendingPick = true;
        }
        app->clickCandidate = false;
    }
}

static void onCursor(GLFWwindow* win, double x, double y) {
    ImGui_ImplGlfw_CursorPosCallback(win, x, y);
    auto* app = g_app;
    if (!app) return;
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
    if (g_app && !ImGui::GetIO().WantCaptureMouse)
        g_app->camera.zoom((float)yoffset);
}

static void onChar(GLFWwindow* win, unsigned int codepoint) {
    ImGui_ImplGlfw_CharCallback(win, codepoint);
}

static void selectAtCursor(App& app, SolarSystem& system, GLFWwindow* window) {
    if (!app.pendingPick) return;
    app.pendingPick = false;
    if (app.sizeView) return;

    int width = 0, height = 0;
    glfwGetWindowSize(window, &width, &height);
    if (width <= 0 || height <= 0) return;

    const float x = 2.0f * static_cast<float>(app.clickX) / width - 1.0f;
    const float y = 1.0f - 2.0f * static_cast<float>(app.clickY) / height;
    const float aspect = static_cast<float>(width) / height;
    const glm::mat4 inverseViewProjection =
        glm::inverse(app.camera.projection(aspect) * app.camera.view());
    glm::vec4 nearPoint = inverseViewProjection * glm::vec4(x, y, -1.0f, 1.0f);
    glm::vec4 farPoint = inverseViewProjection * glm::vec4(x, y, 1.0f, 1.0f);
    nearPoint /= nearPoint.w;
    farPoint /= farPoint.w;
    const glm::vec3 origin = app.camera.position();
    const glm::vec3 direction = glm::normalize(glm::vec3(farPoint - nearPoint));

    float closest = std::numeric_limits<float>::max();
    int hitIndex = -1;
    for (int i = 0; i < static_cast<int>(system.bodies.size()); ++i) {
        const glm::vec3 center = system.position(i);
        const glm::vec3 offset = origin - center;
        const float b = glm::dot(offset, direction);
        const float pickRadius = system.bodies[i].radius * system.displayScale;
        const float c = glm::dot(offset, offset) - pickRadius * pickRadius;
        const float discriminant = b * b - c;
        if (discriminant < 0.0f) continue;
        float distance = -b - std::sqrt(discriminant);
        if (distance < 0.0f) distance = -b + std::sqrt(discriminant);
        if (distance >= 0.0f && distance < closest) {
            closest = distance;
            hitIndex = i;
        }
    }
    if (hitIndex >= 0) {
        app.selectedIndex = hitIndex;
        app.followCamera = true;
    }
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
    g_app = &app;
    if (startDistance > 0.0f) app.camera.distance = startDistance;
    UI ui;
    ui.init(window);
    glfwSetFramebufferSizeCallback(window, onFramebufferSize);
    glfwSetKeyCallback(window, onKey);
    glfwSetMouseButtonCallback(window, onMouseButton);
    glfwSetCursorPosCallback(window, onCursor);
    glfwSetScrollCallback(window, onScroll);
    glfwSetCharCallback(window, onChar);

    try {
        SolarSystem system;
        Renderer renderer;
        renderer.init(system);

        double lastTime = glfwGetTime();
        int frame = 0;

        while (!glfwWindowShouldClose(window)) {
            selectAtCursor(app, system, window);
            if (app.resetRequested) {
                system.reset();
                app.camera.reset();
                app.paused = false;
                app.speed = 1.0f;
                app.selectedIndex = 3;
                app.followCamera = false;
                app.tourEnabled = false;
                app.tourElapsed = 0.0f;
                app.sizeView = false;
                app.orthographic = false;
                app.reverseTime = false;
                app.elapsedDays = 0.0f;
                app.resetRequested = false;
            }

            // Delta time: motion depends on seconds, not on how fast the computer is.
            const double now = glfwGetTime();
            const float dt = (float)(now - lastTime);
            lastTime = now;

            // 1. Update the simulation.
            if (!app.paused) {
                const float direction = app.reverseTime ? -1.0f : 1.0f;
                system.update(dt * app.speed * direction);
                app.elapsedDays += dt * app.speed * direction;
            }

            if (app.selectedIndex >= 0 && app.selectedIndex < (int)system.bodies.size()) {
                const glm::vec3 selectedPos = system.position(app.selectedIndex);
                if (app.followCamera)
                    app.camera.moveToward(selectedPos, 8.0f + system.bodies[app.selectedIndex].radius * 4.0f, dt);
            }

            if (app.tourEnabled) {
                if (!app.paused) app.tourElapsed += dt;
                const int tourIndex = 1 + (int)(app.tourElapsed / 5.0f) % 8;
                if (app.selectedIndex != tourIndex) {
                    app.selectedIndex = tourIndex;
                    app.followCamera = true;
                }
            } else {
                app.tourElapsed = 0.0f;
            }

            if (app.sizeView) {
                app.followCamera = false;
                app.camera.yaw = 0.0f;
                app.camera.pitch = 12.0f;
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
            renderer.setAsteroidsVisible(app.asteroidsVisible);
            renderer.setWireframe(app.wireframe);
            renderer.setLightingComponents(app.ambientEnabled, app.diffuseEnabled,
                                           app.specularEnabled);
            renderer.setCityLightsEnabled(app.cityLightsEnabled);
            renderer.setBloomEnabled(app.bloomEnabled);
            renderer.setEclipseVisible(app.eclipseLabEnabled);
            renderer.render(system, app.camera, aspect, fbw, fbh);

            ui.render(app, system, aspect);

            if (app.screenshotRequested) {
                try {
                    const std::string path = saveScreenshot(fbw, fbh);
                    std::printf("Screenshot saved to %s\n", path.c_str());
                    app.screenshotRequested = false;
                } catch (const std::exception& e) {
                    std::fprintf(stderr, "Screenshot failed: %s\n", e.what());
                    app.screenshotRequested = false;
                }
            }

            glfwSwapBuffers(window);
            glfwPollEvents();

            if (maxFrames > 0 && ++frame >= maxFrames) break;
        }

        renderer.shutdown();
        ui.shutdown();
        g_app = nullptr;
    } catch (const std::exception& e) {
        std::fprintf(stderr, "Error: %s\n", e.what());
        glfwDestroyWindow(window);
        glfwTerminate();
        return 1;
    }

    glfwDestroyWindow(window);
    glfwTerminate();
    g_app = nullptr;
    return 0;
}
