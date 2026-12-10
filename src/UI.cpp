#include "UI.h"

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <stdexcept>

void UI::init(GLFWwindow* window) {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImGui::GetIO().IniFilename = nullptr;
    ImGui::StyleColorsDark();
    if (!ImGui_ImplGlfw_InitForOpenGL(window, false)) {
        ImGui::DestroyContext();
        throw std::runtime_error("Could not initialize Dear ImGui GLFW backend.");
    }
    if (!ImGui_ImplOpenGL3_Init("#version 330")) {
        ImGui_ImplGlfw_Shutdown();
        ImGui::DestroyContext();
        throw std::runtime_error("Could not initialize Dear ImGui OpenGL backend.");
    }
}

void UI::shutdown() {
    ImGui_ImplOpenGL3_Shutdown();
    ImGui_ImplGlfw_Shutdown();
    ImGui::DestroyContext();
}

void UI::render(App& app, SolarSystem& system, float aspect) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    if (app.quizEnabled && lastSelection_ >= 0 &&
        app.selectedIndex != lastSelection_ &&
        app.selectedIndex != app.quizTarget) {
        ++app.quizAttempts;
        quizMessage_ = "Not that one. Try again.";
    } else if (app.quizEnabled && lastSelection_ >= 0 &&
               app.selectedIndex == app.quizTarget) {
        ++app.quizAttempts;
        ++app.quizScore;
        quizMessage_ = "Correct!";
        app.quizTarget = 1 + (app.quizTarget % 8);
    }

    if (!app.sizeView) {
        ImGui::SetNextWindowPos(ImVec2(12, 12), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(210, 400), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowCollapsed(false, ImGuiCond_Once);
        ImGui::Begin("Celestial Bodies");
        for (int i = 0; i < (int)system.bodies.size(); ++i) {
            if (ImGui::Selectable(system.bodies[i].name.c_str(), app.selectedIndex == i)) {
                app.selectedIndex = i;
                app.followCamera = true;
            }
        }
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x - 310.0f, 12.0f), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(298, 400), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowCollapsed(false, ImGuiCond_Once);
        ImGui::Begin("Planet Information");
        if (app.selectedIndex >= 0 && app.selectedIndex < (int)system.bodies.size()) {
            const Planet& p = system.bodies[app.selectedIndex];
            ImGui::TextUnformatted(p.name.c_str());
            ImGui::Separator();
            if (p.diameterKm > 0.0f) ImGui::Text("Diameter: %.0f km", p.diameterKm);
            if (p.distanceMillionKm > 0.0f) ImGui::Text("Distance: %.1f million km", p.distanceMillionKm);
            if (p.orbitalPeriodDays > 0.0f) ImGui::Text("Orbital period: %.2f days", p.orbitalPeriodDays);
            if (p.rotationPeriodHours != 0.0f) ImGui::Text("Rotation period: %.2f hours", p.rotationPeriodHours);
            ImGui::Text("Known moons: %d", p.moonCount);
            ImGui::Spacing();
            ImGui::TextWrapped("%s", p.description.c_str());
        }
        ImGui::End();
    }

    lastSelection_ = app.selectedIndex;

    ImGui::SetNextWindowPos(ImVec2(12, ImGui::GetIO().DisplaySize.y - 222.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x - 24.0f, 210), ImGuiCond_Always);
    ImGui::SetNextWindowCollapsed(false, ImGuiCond_Once);
    ImGui::Begin("Simulation Controls and Labs", nullptr,
                 ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    if (ImGui::Button(app.paused ? "Resume" : "Pause")) app.paused = !app.paused;
    ImGui::SameLine();
    if (ImGui::Button("Reset")) {
        app.resetRequested = true;
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(220.0f);
    ImGui::SliderFloat("Speed", &app.speed, 0.05f, 64.0f, "%.2fx", ImGuiSliderFlags_Logarithmic);
    ImGui::SameLine();
    ImGui::Text("Simulated days: %.1f", app.elapsedDays);
    ImGui::SameLine();
    ImGui::Checkbox("Reverse time", &app.reverseTime);
    ImGui::Checkbox("Orbits", &app.orbitsVisible);
    ImGui::SameLine();
    ImGui::Checkbox("Lighting", &app.lightingEnabled);
    ImGui::SameLine();
    ImGui::Checkbox("Textures", &app.texturesEnabled);
    ImGui::SameLine();
    ImGui::Checkbox("Labels", &app.labelsVisible);
    ImGui::SameLine();
    ImGui::Checkbox("Asteroid belt", &app.asteroidsVisible);
    ImGui::SameLine();
    ImGui::Checkbox("Follow", &app.followCamera);
    ImGui::SameLine();
    ImGui::Checkbox("Tour", &app.tourEnabled);
    ImGui::SameLine();
    ImGui::Checkbox("Size view", &app.sizeView);
    ImGui::SameLine();
    ImGui::Checkbox("Orthographic", &app.orthographic);

    ImGui::SetNextItemWidth(140.0f);
    ImGui::SliderFloat("Display scale", &system.displayScale, 0.35f, 2.5f, "%.2fx");
    ImGui::SameLine();
    ImGui::Checkbox("Quiz", &app.quizEnabled);
    ImGui::SameLine();
    if (ImGui::Button("Save screenshot (F12)")) app.screenshotRequested = true;
    if (app.quizEnabled) {
        ImGui::SameLine();
        ImGui::Text("Find %s  Score %d/%d  %s",
                    system.bodies[app.quizTarget].name.c_str(),
                    app.quizScore, app.quizAttempts, quizMessage_.c_str());
    }

    if (app.selectedIndex >= 0 &&
        app.selectedIndex < static_cast<int>(system.bodies.size())) {
        Planet& p = system.bodies[app.selectedIndex];
        if (ImGui::CollapsingHeader("Orbit Lab")) {
            ImGui::SetNextItemWidth(160.0f);
            ImGui::SliderFloat("Orbit radius", &p.orbitRadius, 0.0f, 80.0f);
            ImGui::SameLine();
            ImGui::SetNextItemWidth(150.0f);
            ImGui::SliderFloat("Eccentricity", &p.eccentricity, 0.0f, 0.8f);
            ImGui::SameLine();
            ImGui::SetNextItemWidth(150.0f);
            ImGui::SliderFloat("Inclination", &p.orbitInclination, -45.0f, 45.0f, "%.1f deg");
            ImGui::SameLine();
            ImGui::SetNextItemWidth(150.0f);
            ImGui::SliderFloat("Orbit speed", &p.orbitSpeed, -3.0f, 3.0f, "%.3f");
        }
        if (ImGui::CollapsingHeader("Planet Workshop")) {
            if (ImGui::ColorEdit3("Surface color", &p.color.x)) p.customColor = true;
            ImGui::Checkbox("Use custom color", &p.customColor);
            ImGui::SliderFloat("Visual radius", &p.radius, 0.1f, 4.0f);
            if (ImGui::Button("Create procedural planet")) {
                app.selectedIndex = system.addWorkshopPlanet();
                app.followCamera = true;
            }
        }
    }

    if (ImGui::CollapsingHeader("Graphics Lab")) {
        ImGui::Checkbox("Wireframe", &app.wireframe);
        ImGui::SameLine();
        ImGui::Checkbox("Ambient", &app.ambientEnabled);
        ImGui::SameLine();
        ImGui::Checkbox("Diffuse", &app.diffuseEnabled);
        ImGui::SameLine();
        ImGui::Checkbox("Specular", &app.specularEnabled);
        ImGui::SameLine();
        ImGui::Checkbox("Earth city lights", &app.cityLightsEnabled);
        ImGui::SameLine();
        ImGui::Checkbox("Bloom", &app.bloomEnabled);
    }

    ImGui::Checkbox("Eclipse Lab", &app.eclipseLabEnabled);
    if (app.eclipseLabEnabled && system.bodies.size() > 9) {
        const glm::vec3 earth = system.position(3);
        const glm::vec3 moon = system.position(9);
        const glm::vec3 sun = system.position(system.sunIndex);
        const glm::vec3 earthToMoonVector = moon - earth;
        const glm::vec3 earthToMoon = glm::normalize(earthToMoonVector);
        const glm::vec3 earthToSun = glm::normalize(sun - earth);
        const float solarAlignment = glm::dot(earthToMoon, earthToSun);
        const float solarAxisOffset = glm::length(glm::cross(earthToMoonVector, earthToSun));
        const glm::vec3 moonToSun = glm::normalize(sun - moon);
        const glm::vec3 earthFromMoon = glm::normalize(earth - moon);
        const float lunarAlignment = glm::dot(moonToSun, earthFromMoon);
        const glm::vec3 moonToEarthVector = earth - moon;
        const float lunarAxisOffset =
            glm::length(glm::cross(moonToEarthVector, glm::normalize(sun - moon)));
        const bool solarEclipse = solarAlignment > 0.94f &&
                                  solarAxisOffset < system.bodies[3].radius +
                                                        system.bodies[9].radius;
        const bool lunarEclipse = lunarAlignment > 0.94f &&
                                  lunarAxisOffset < system.bodies[3].radius +
                                                        system.bodies[9].radius;
        ImGui::SameLine();
        ImGui::Text("Solar %s (%.2f, %.2f) | Lunar %s (%.2f, %.2f)",
                    solarEclipse ? "shadow" : "clear",
                    solarAlignment, solarAxisOffset,
                    lunarEclipse ? "shadow" : "clear",
                    lunarAlignment, lunarAxisOffset);
        if (ImGui::IsItemHovered()) {
            ImGui::SetTooltip("First pair: solar alignment and offset. Second pair: lunar alignment and offset, in scene units.");
        }
    }
    ImGui::End();

    if (app.labelsVisible && !app.sizeView) {
        const glm::mat4 viewProjection = app.camera.projection(aspect) * app.camera.view();
        ImDrawList* draw = ImGui::GetBackgroundDrawList();
        for (int i = 0; i < static_cast<int>(system.bodies.size()); ++i) {
            const Planet& body = system.bodies[i];
            const glm::vec4 clip = viewProjection * glm::vec4(system.position(i), 1.0f);
            if (clip.w <= 0.0f) continue;
            const glm::vec3 ndc = glm::vec3(clip) / clip.w;
            if (ndc.x < -1.0f || ndc.x > 1.0f || ndc.y < -1.0f || ndc.y > 1.0f ||
                ndc.z < -1.0f || ndc.z > 1.0f) continue;
            const ImVec2 pos((ndc.x * 0.5f + 0.5f) * ImGui::GetIO().DisplaySize.x,
                             (1.0f - (ndc.y * 0.5f + 0.5f)) * ImGui::GetIO().DisplaySize.y);
            draw->AddText(ImVec2(pos.x + 5.0f, pos.y + 5.0f),
                          IM_COL32(240, 240, 240, 220), body.name.c_str());
        }
    }

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
