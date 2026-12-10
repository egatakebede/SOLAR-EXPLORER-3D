#pragma once
#include <glad/gl.h>
#include "Camera.h"
#include "Mesh.h"
#include "Shader.h"
#include "SolarSystem.h"
#include "TextureManager.h"

// Draws a SolarSystem. Reads the simulation, never changes it.
class Renderer {
public:
    // Needs a current OpenGL context. Throws on a shader error.
    void init(const SolarSystem& system);
    void shutdown();

    void render(const SolarSystem& system, const Camera& camera, float aspect);
    void render(const SolarSystem& system, const Camera& camera, float aspect,
                int framebufferWidth, int framebufferHeight);

private:
    Shader planetShader_;
    Shader sunShader_;
    Shader atmosphereShader_;
    Shader ringShader_;
    Shader bloomExtractShader_;
    Shader bloomBlurShader_;
    Shader bloomCompositeShader_;
    Mesh sphere_;
    Mesh ringMesh_;
    TextureManager textures_;

    GLuint orbitVao_ = 0;
    GLuint orbitVbo_ = 0;
    GLsizei orbitVertexCount_ = 0;
    GLsizei orbitBodyCount_ = -1;
    GLuint starVao_ = 0;
    GLuint starVbo_ = 0;
    GLsizei starVertexCount_ = 0;
    GLuint asteroidVao_ = 0;
    GLuint asteroidVbo_ = 0;
    GLsizei asteroidVertexCount_ = 0;
    GLuint fullscreenVao_ = 0;
    GLuint fullscreenVbo_ = 0;
    GLuint sceneFbo_ = 0;
    GLuint sceneColor_ = 0;
    GLuint sceneDepth_ = 0;
    GLuint brightFbo_ = 0;
    GLuint brightColor_ = 0;
    GLuint pingpongFbo_[2]{};
    GLuint pingpongColor_[2]{};
    int bloomWidth_ = 0;
    int bloomHeight_ = 0;
    int bloomPassWidth_ = 0;
    int bloomPassHeight_ = 0;

    bool orbitsVisible_ = true;
    bool lightingEnabled_ = true;
    bool texturesEnabled_ = true;
    bool sizeView_ = false;
    bool asteroidsVisible_ = true;
    bool wireframe_ = false;
    bool ambientEnabled_ = true;
    bool diffuseEnabled_ = true;
    bool specularEnabled_ = true;
    bool cityLightsEnabled_ = true;
    bool bloomEnabled_ = true;
    bool eclipseVisible_ = false;

public:
    void setOrbitsVisible(bool visible) { orbitsVisible_ = visible; }
    void setLightingEnabled(bool enabled) { lightingEnabled_ = enabled; }
    void setTexturesEnabled(bool enabled) { texturesEnabled_ = enabled; }
    void setSizeView(bool enabled) { sizeView_ = enabled; }
    void setAsteroidsVisible(bool enabled) { asteroidsVisible_ = enabled; }
    void setWireframe(bool enabled) { wireframe_ = enabled; }
    void setLightingComponents(bool ambient, bool diffuse, bool specular) {
        ambientEnabled_ = ambient;
        diffuseEnabled_ = diffuse;
        specularEnabled_ = specular;
    }
    void setCityLightsEnabled(bool enabled) { cityLightsEnabled_ = enabled; }
    void setBloomEnabled(bool enabled) { bloomEnabled_ = enabled; }
    void setEclipseVisible(bool enabled) { eclipseVisible_ = enabled; }

private:
    void resizeBloomTargets(int width, int height);
};
