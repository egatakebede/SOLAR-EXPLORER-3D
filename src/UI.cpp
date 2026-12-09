#include "UI.h"

#include <imgui.h>
#include <backends/imgui_impl_glfw.h>
#include <backends/imgui_impl_opengl3.h>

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

void UI::render(SolarSystem& system, float& elapsedDays,
                int& selectedIndex, bool& paused, float& speed,
                bool& orbitsVisible, bool& lightingEnabled,
                bool& texturesEnabled, bool& followCamera,
                bool& tourEnabled, bool& sizeView,
                bool& orthographic, bool& resetRequested) {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();

    if (!sizeView) {
        ImGui::SetNextWindowPos(ImVec2(12, 12), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowSize(ImVec2(210, 400), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowCollapsed(false, ImGuiCond_Once);
        ImGui::Begin("Celestial Bodies");
        for (int i = 0; i < (int)system.bodies.size(); ++i) {
            if (i == 0) continue;
            if (ImGui::Selectable(system.bodies[i].name.c_str(), selectedIndex == i)) {
                selectedIndex = i;
                followCamera = true;
            }
        }
        ImGui::End();

        ImGui::SetNextWindowPos(ImVec2(ImGui::GetIO().DisplaySize.x - 310.0f, 12.0f), ImGuiCond_Always);
        ImGui::SetNextWindowSize(ImVec2(298, 400), ImGuiCond_FirstUseEver);
        ImGui::SetNextWindowCollapsed(false, ImGuiCond_Once);
        ImGui::Begin("Planet Information");
        if (selectedIndex >= 0 && selectedIndex < (int)system.bodies.size()) {
            const Planet& p = system.bodies[selectedIndex];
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

    ImGui::SetNextWindowPos(ImVec2(12, ImGui::GetIO().DisplaySize.y - 150.0f), ImGuiCond_Always);
    ImGui::SetNextWindowSize(ImVec2(ImGui::GetIO().DisplaySize.x - 24.0f, 138), ImGuiCond_Always);
    ImGui::SetNextWindowCollapsed(false, ImGuiCond_Once);
    ImGui::Begin("Simulation Controls", nullptr,
                 ImGuiWindowFlags_NoResize | ImGuiWindowFlags_NoMove);
    if (ImGui::Button(paused ? "Resume" : "Pause")) paused = !paused;
    ImGui::SameLine();
    if (ImGui::Button("Reset")) {
        resetRequested = true;
    }
    ImGui::SameLine();
    ImGui::SetNextItemWidth(220.0f);
    ImGui::SliderFloat("Speed", &speed, 0.05f, 64.0f, "%.2fx", ImGuiSliderFlags_Logarithmic);
    ImGui::SameLine();
    ImGui::Text("Earth days: %.1f", elapsedDays);
    ImGui::TextDisabled("Hotkeys: Space pause  +/- speed  1-8 select  O orbits  L lighting  F follow  G tour  C size view  P projection  R reset");
    ImGui::Checkbox("Orbits", &orbitsVisible);
    ImGui::SameLine();
    ImGui::Checkbox("Lighting", &lightingEnabled);
    ImGui::SameLine();
    ImGui::Checkbox("Textures/checker", &texturesEnabled);
    ImGui::SameLine();
    ImGui::Checkbox("Follow", &followCamera);
    ImGui::SameLine();
    ImGui::Checkbox("Tour", &tourEnabled);
    ImGui::SameLine();
    ImGui::Checkbox("Size view", &sizeView);
    ImGui::SameLine();
    ImGui::Checkbox("Orthographic", &orthographic);

    if (selectedIndex > 0) {
        Planet& p = system.bodies[selectedIndex];
        ImGui::SliderFloat("Orbit size", &p.orbitRadius, 3.0f, 80.0f);
        ImGui::SameLine();
        ImGui::SliderFloat("Orbit period", &p.orbitSpeed, 0.01f, 3.0f);
    }
    ImGui::End();

    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}
