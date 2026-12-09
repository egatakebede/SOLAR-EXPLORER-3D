#pragma once
#include <glad/gl.h>
#include "Camera.h"
#include "Mesh.h"
#include "Shader.h"
#include "SolarSystem.h"

// Draws a SolarSystem. Reads the simulation, never changes it.
class Renderer {
public:
    // Needs a current OpenGL context. Throws on a shader error.
    void init();
    void shutdown();

    void render(const SolarSystem& system, const Camera& camera, float aspect);

private:
    Shader planetShader_;
    Shader sunShader_;
    Shader atmosphereShader_;
    Shader ringShader_;
    Mesh sphere_;
    Mesh ringMesh_;

    GLuint orbitVao_ = 0;
    GLuint orbitVbo_ = 0;
    GLsizei orbitVertexCount_ = 0;
    GLuint starVao_ = 0;
    GLuint starVbo_ = 0;
    GLsizei starVertexCount_ = 0;

    bool orbitsVisible_ = true;
    bool lightingEnabled_ = true;
    bool texturesEnabled_ = true;
    bool sizeView_ = false;

public:
    void setOrbitsVisible(bool visible) { orbitsVisible_ = visible; }
    void setLightingEnabled(bool enabled) { lightingEnabled_ = enabled; }
    void setTexturesEnabled(bool enabled) { texturesEnabled_ = enabled; }
    void setSizeView(bool enabled) { sizeView_ = enabled; }
};
