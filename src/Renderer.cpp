#include "Renderer.h"

#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

void Renderer::init(const SolarSystem& system) {
    planetShader_ = Shader("body.vert", "planet.frag");
    sunShader_ = Shader("body.vert", "sun.frag");
    atmosphereShader_ = Shader("body.vert", "atmosphere.frag");
    ringShader_ = Shader("body.vert", "ring.frag");
    bloomExtractShader_ = Shader("fullscreen.vert", "bloom_extract.frag");
    bloomBlurShader_ = Shader("fullscreen.vert", "bloom_blur.frag");
    bloomCompositeShader_ = Shader("fullscreen.vert", "bloom_composite.frag");
    sphere_ = Mesh::sphere();
    ringMesh_ = Mesh::ring(2.05f, 3.25f);
    for (const Planet& body : system.bodies) {
        if (!body.texture.empty()) textures_.load(body.texture, body.texture);
        if (!body.cloudTexture.empty()) textures_.load(body.cloudTexture, body.cloudTexture);
    }
    textures_.load("textures/2k_saturn_ring_alpha.png",
                   "textures/2k_saturn_ring_alpha.png");

    glEnable(GL_DEPTH_TEST);
    glEnable(GL_MULTISAMPLE);
    glClearColor(0.01f, 0.01f, 0.03f, 1.0f);

    std::vector<float> starVertices;
    std::mt19937 rng(1947);
    std::uniform_real_distribution<float> angleDist(0.0f, 6.2831853f);
    std::uniform_real_distribution<float> radiusDist(45.0f, 250.0f);
    for (int i = 0; i < 900; ++i) {
        float a = angleDist(rng);
        float r = radiusDist(rng);
        float y = std::uniform_real_distribution<float>(-80.0f, 80.0f)(rng);
        starVertices.insert(starVertices.end(), {r * std::cos(a), y, r * std::sin(a),
                                                  0.0f, 1.0f, 0.0f, 0.0f, 0.0f});
    }
    starVertexCount_ = (GLsizei)starVertices.size() / 8;
    glGenVertexArrays(1, &starVao_);
    glGenBuffers(1, &starVbo_);
    glBindVertexArray(starVao_);
    glBindBuffer(GL_ARRAY_BUFFER, starVbo_);
    glBufferData(GL_ARRAY_BUFFER, starVertices.size() * sizeof(float), starVertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
    glBindVertexArray(0);

    std::vector<float> asteroidVertices;
    std::uniform_real_distribution<float> orbitDist(16.2f, 17.5f);
    std::uniform_real_distribution<float> heightDist(-0.2f, 0.2f);
    for (int i = 0; i < 650; ++i) {
        const float a = angleDist(rng);
        const float r = orbitDist(rng);
        asteroidVertices.insert(asteroidVertices.end(),
                                {r * std::cos(a), heightDist(rng), r * std::sin(a),
                                 0.0f, 1.0f, 0.0f, 0.0f, 0.0f});
    }
    asteroidVertexCount_ = static_cast<GLsizei>(asteroidVertices.size() / 8);
    glGenVertexArrays(1, &asteroidVao_);
    glGenBuffers(1, &asteroidVbo_);
    glBindVertexArray(asteroidVao_);
    glBindBuffer(GL_ARRAY_BUFFER, asteroidVbo_);
    glBufferData(GL_ARRAY_BUFFER, asteroidVertices.size() * sizeof(float),
                 asteroidVertices.data(), GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
                          (void*)(3 * sizeof(float)));
    glEnableVertexAttribArray(2);
    glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float),
                          (void*)(6 * sizeof(float)));
    glBindVertexArray(0);

    const float fullscreenVertices[] = {
        -1.0f, -1.0f, 0.0f, 0.0f,
         1.0f, -1.0f, 1.0f, 0.0f,
         1.0f,  1.0f, 1.0f, 1.0f,
        -1.0f, -1.0f, 0.0f, 0.0f,
         1.0f,  1.0f, 1.0f, 1.0f,
        -1.0f,  1.0f, 0.0f, 1.0f
    };
    glGenVertexArrays(1, &fullscreenVao_);
    glGenBuffers(1, &fullscreenVbo_);
    glBindVertexArray(fullscreenVao_);
    glBindBuffer(GL_ARRAY_BUFFER, fullscreenVbo_);
    glBufferData(GL_ARRAY_BUFFER, sizeof(fullscreenVertices), fullscreenVertices, GL_STATIC_DRAW);
    glEnableVertexAttribArray(0);
    glVertexAttribPointer(0, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float), (void*)0);
    glEnableVertexAttribArray(1);
    glVertexAttribPointer(1, 2, GL_FLOAT, GL_FALSE, 4 * sizeof(float),
                          (void*)(2 * sizeof(float)));
    glBindVertexArray(0);
}

void Renderer::shutdown() {
    sphere_.destroy();
    ringMesh_.destroy();
    textures_.shutdown();
    glDeleteBuffers(1, &orbitVbo_);
    glDeleteVertexArrays(1, &orbitVao_);
    glDeleteBuffers(1, &starVbo_);
    glDeleteVertexArrays(1, &starVao_);
    glDeleteBuffers(1, &asteroidVbo_);
    glDeleteVertexArrays(1, &asteroidVao_);
    glDeleteBuffers(1, &fullscreenVbo_);
    glDeleteVertexArrays(1, &fullscreenVao_);
    glDeleteRenderbuffers(1, &sceneDepth_);
    glDeleteTextures(1, &sceneColor_);
    glDeleteFramebuffers(1, &sceneFbo_);
    glDeleteTextures(1, &brightColor_);
    glDeleteFramebuffers(1, &brightFbo_);
    glDeleteTextures(2, pingpongColor_);
    glDeleteFramebuffers(2, pingpongFbo_);
}

void Renderer::render(const SolarSystem& system, const Camera& camera, float aspect) {
    GLint viewport[4]{};
    glGetIntegerv(GL_VIEWPORT, viewport);
    render(system, camera, aspect, viewport[2], viewport[3]);
}

void Renderer::resizeBloomTargets(int width, int height) {
    if (width <= 0 || height <= 0 || (width == bloomWidth_ && height == bloomHeight_)) return;
    bloomWidth_ = width;
    bloomHeight_ = height;
    bloomPassWidth_ = std::max(1, width / 2);
    bloomPassHeight_ = std::max(1, height / 2);

    auto allocateTexture = [](GLuint& texture, int textureWidth, int textureHeight) {
        if (texture == 0) glGenTextures(1, &texture);
        glBindTexture(GL_TEXTURE_2D, texture);
        glTexImage2D(GL_TEXTURE_2D, 0, GL_RGBA16F, textureWidth, textureHeight, 0,
                     GL_RGBA, GL_FLOAT, nullptr);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_EDGE);
        glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_EDGE);
    };

    if (sceneFbo_ == 0) glGenFramebuffers(1, &sceneFbo_);
    if (sceneDepth_ == 0) glGenRenderbuffers(1, &sceneDepth_);
    allocateTexture(sceneColor_, width, height);
    glBindFramebuffer(GL_FRAMEBUFFER, sceneFbo_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, sceneColor_, 0);
    glBindRenderbuffer(GL_RENDERBUFFER, sceneDepth_);
    glRenderbufferStorage(GL_RENDERBUFFER, GL_DEPTH_COMPONENT24, width, height);
    glFramebufferRenderbuffer(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_RENDERBUFFER, sceneDepth_);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        throw std::runtime_error("Could not create the bloom scene framebuffer.");

    if (brightFbo_ == 0) glGenFramebuffers(1, &brightFbo_);
    allocateTexture(brightColor_, bloomPassWidth_, bloomPassHeight_);
    glBindFramebuffer(GL_FRAMEBUFFER, brightFbo_);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D, brightColor_, 0);
    if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
        throw std::runtime_error("Could not create the bloom extraction framebuffer.");

    if (pingpongFbo_[0] == 0) glGenFramebuffers(2, pingpongFbo_);
    if (pingpongColor_[0] == 0) glGenTextures(2, pingpongColor_);
    for (int i = 0; i < 2; ++i) {
        allocateTexture(pingpongColor_[i], bloomPassWidth_, bloomPassHeight_);
        glBindFramebuffer(GL_FRAMEBUFFER, pingpongFbo_[i]);
        glFramebufferTexture2D(GL_FRAMEBUFFER, GL_COLOR_ATTACHMENT0, GL_TEXTURE_2D,
                               pingpongColor_[i], 0);
        if (glCheckFramebufferStatus(GL_FRAMEBUFFER) != GL_FRAMEBUFFER_COMPLETE)
            throw std::runtime_error("Could not create a bloom blur framebuffer.");
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void Renderer::render(const SolarSystem& system, const Camera& camera, float aspect,
                      int framebufferWidth, int framebufferHeight) {
    if (bloomEnabled_ && framebufferWidth > 0 && framebufferHeight > 0) {
        resizeBloomTargets(framebufferWidth, framebufferHeight);
        glBindFramebuffer(GL_FRAMEBUFFER, sceneFbo_);
    } else {
        glBindFramebuffer(GL_FRAMEBUFFER, 0);
    }
    glViewport(0, 0, framebufferWidth, framebufferHeight);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    const glm::mat4 view = camera.view();
    const glm::mat4 proj = camera.projection(aspect);
    const glm::vec3 camPos = camera.position();
    const glm::vec3 sunPos = system.position(system.sunIndex);

    // Stars are static world-space points.
    glDisable(GL_DEPTH_TEST);
    glPointSize(1.5f);
    sunShader_.use();
    sunShader_.setMat4("uView", view);
    sunShader_.setMat4("uProj", proj);
    sunShader_.setMat4("uModel", glm::mat4(1.0f));
    sunShader_.setMat3("uNormalMat", glm::mat3(1.0f));
    sunShader_.setVec3("uViewPos", camPos);
    sunShader_.setVec3("uColor", glm::vec3(0.90f, 0.92f, 1.0f));
    sunShader_.setInt("uHasTexture", 0);
    glBindVertexArray(starVao_);
    glDrawArrays(GL_POINTS, 0, starVertexCount_);
    glBindVertexArray(0);
    glEnable(GL_DEPTH_TEST);

    if (asteroidsVisible_ && !sizeView_) {
        glPointSize(2.0f);
        sunShader_.use();
        sunShader_.setMat4("uView", view);
        sunShader_.setMat4("uProj", proj);
        sunShader_.setMat4("uModel", glm::scale(glm::mat4(1.0f),
                                                 glm::vec3(system.displayScale)));
        sunShader_.setMat3("uNormalMat", glm::mat3(1.0f));
        sunShader_.setVec3("uViewPos", camPos);
        sunShader_.setVec3("uColor", glm::vec3(0.55f, 0.43f, 0.31f));
        glBindVertexArray(asteroidVao_);
        glDrawArrays(GL_POINTS, 0, asteroidVertexCount_);
        glBindVertexArray(0);
    }

    if (orbitsVisible_ && !sizeView_) {
        glDisable(GL_DEPTH_TEST);
        planetShader_.use();
        planetShader_.setMat4("uView", view);
        planetShader_.setMat4("uProj", proj);
        planetShader_.setMat4("uModel", glm::mat4(1.0f));
        planetShader_.setMat3("uNormalMat", glm::mat3(1.0f));
        planetShader_.setVec3("uViewPos", camPos);
        planetShader_.setVec3("uColor", glm::vec3(0.18f, 0.22f, 0.28f));
        planetShader_.setVec3("uLightPos", sunPos);
        planetShader_.setFloat("uAmbient", 1.0f);
        planetShader_.setInt("uChecker", 0);
        planetShader_.setInt("uHasTexture", 0);
        planetShader_.setInt("uClouds", 0);
        planetShader_.setInt("uAmbientEnabled", 1);
        planetShader_.setInt("uDiffuseEnabled", 0);
        planetShader_.setInt("uSpecularEnabled", 0);
        planetShader_.setInt("uCityLights", 0);
        planetShader_.setInt("uEclipseEnabled", 0);

        GLsizei orbitBodyCount = 0;
        for (size_t i = 1; i < system.bodies.size(); ++i) {
            if (system.bodies[i].parent == system.sunIndex) ++orbitBodyCount;
        }
        if (orbitVao_ == 0 || orbitBodyCount_ != orbitBodyCount) {
            glDeleteBuffers(1, &orbitVbo_);
            glDeleteVertexArrays(1, &orbitVao_);
            std::vector<float> vertices;
            for (size_t i = 1; i < system.bodies.size(); ++i) {
                const Planet& p = system.bodies[i];
                if (p.parent != system.sunIndex) continue;
                for (int j = 0; j < 128; ++j) {
                    float a = 6.2831853f * (float)j / 128.0f;
                    const float e = glm::clamp(p.eccentricity, 0.0f, 0.8f);
                    const float x = p.orbitRadius * (std::cos(a) - e) * system.displayScale;
                    const float z = p.orbitRadius * std::sqrt(1.0f - e * e) *
                                    std::sin(a) * system.displayScale;
                    const float inclination = glm::radians(p.orbitInclination);
                    vertices.insert(vertices.end(), {x,
                                                     -std::sin(inclination) * z,
                                                     std::cos(inclination) * z,
                                                     0.0f, 1.0f, 0.0f, 0.0f, 0.0f});
                }
            }
            orbitVertexCount_ = (GLsizei)vertices.size() / 8;
            orbitBodyCount_ = orbitBodyCount;
            glGenVertexArrays(1, &orbitVao_);
            glGenBuffers(1, &orbitVbo_);
            glBindVertexArray(orbitVao_);
            glBindBuffer(GL_ARRAY_BUFFER, orbitVbo_);
            glBufferData(GL_ARRAY_BUFFER, vertices.size() * sizeof(float), vertices.data(), GL_STATIC_DRAW);
            glEnableVertexAttribArray(0);
            glVertexAttribPointer(0, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)0);
            glEnableVertexAttribArray(1);
            glVertexAttribPointer(1, 3, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(3 * sizeof(float)));
            glEnableVertexAttribArray(2);
            glVertexAttribPointer(2, 2, GL_FLOAT, GL_FALSE, 8 * sizeof(float), (void*)(6 * sizeof(float)));
            glBindVertexArray(0);
        }
        glBindVertexArray(orbitVao_);
        glBindBuffer(GL_ARRAY_BUFFER, orbitVbo_);
        GLsizei orbitIndex = 0;
        for (size_t i = 1; i < system.bodies.size(); ++i) {
            if (system.bodies[i].parent != system.sunIndex) continue;
            std::vector<float> ringVertices;
            ringVertices.reserve(128 * 8);
            for (int j = 0; j < 128; ++j) {
                const float a = 6.2831853f * (float)j / 128.0f;
                const Planet& orbiting = system.bodies[i];
                const float e = glm::clamp(orbiting.eccentricity, 0.0f, 0.8f);
                const float x = orbiting.orbitRadius * (std::cos(a) - e) * system.displayScale;
                const float z = orbiting.orbitRadius * std::sqrt(1.0f - e * e) *
                                std::sin(a) * system.displayScale;
                const float inclination = glm::radians(orbiting.orbitInclination);
                ringVertices.insert(ringVertices.end(), {x,
                                                          -std::sin(inclination) * z,
                                                          std::cos(inclination) * z,
                                                          0.0f, 1.0f, 0.0f, 0.0f, 0.0f});
            }
            const GLint offset = orbitIndex * 128 * 8 * static_cast<GLint>(sizeof(float));
            glBufferSubData(GL_ARRAY_BUFFER, offset,
                            ringVertices.size() * sizeof(float), ringVertices.data());
            glDrawArrays(GL_LINE_LOOP, orbitIndex * 128, 128);
            ++orbitIndex;
        }
        glBindVertexArray(0);
        glEnable(GL_DEPTH_TEST);
    }

    glPolygonMode(GL_FRONT_AND_BACK, wireframe_ ? GL_LINE : GL_FILL);
    for (size_t i = 0; i < system.bodies.size(); ++i) {
        const Planet& p = system.bodies[i];
        if (sizeView_ && (static_cast<int>(i) == system.sunIndex ||
                          (p.parent >= 0 && p.parent != system.sunIndex)))
            continue;
        glm::mat4 model = system.model((int)i);
        if (sizeView_ && i > 0 && i < 9) {
            const int slot = (int)i - 1;
            model = glm::translate(glm::mat4(1.0f), glm::vec3((slot - 3.5f) * 5.2f, 0.0f, 0.0f));
            model = glm::rotate(model, glm::radians(p.axialTilt), glm::vec3(0, 0, 1));
            model = glm::rotate(model, p.spinAngle, glm::vec3(0, 1, 0));
            model = glm::scale(model, glm::vec3(p.radius));
        }
        const Shader& sh = p.emissive ? sunShader_ : planetShader_;

        sh.use();
        sh.setMat4("uView", view);
        sh.setMat4("uProj", proj);
        sh.setVec3("uViewPos", camPos);
        sh.setVec3("uColor", p.color);
        const bool hasTexture = texturesEnabled_ && !p.customColor && !p.texture.empty();
        sh.setInt("uHasTexture", hasTexture ? 1 : 0);
        sh.setInt("uTexture", 0);
        if (hasTexture) textures_.bind(p.texture);
        if (!p.emissive) {
            sh.setVec3("uLightPos", lightingEnabled_ ? sunPos : camPos);
            sh.setFloat("uAmbient", lightingEnabled_ ? 0.06f : 1.0f);
            sh.setInt("uChecker", texturesEnabled_ && !p.customColor ? 1 : 0);
            const bool hasClouds = texturesEnabled_ && !p.cloudTexture.empty();
            sh.setInt("uClouds", hasClouds ? 1 : 0);
            sh.setInt("uCloudTexture", 1);
            if (hasClouds) textures_.bind(p.cloudTexture, 1);
            sh.setInt("uAmbientEnabled", !lightingEnabled_ || ambientEnabled_ ? 1 : 0);
            sh.setInt("uDiffuseEnabled", lightingEnabled_ && diffuseEnabled_ ? 1 : 0);
            sh.setInt("uSpecularEnabled", lightingEnabled_ && specularEnabled_ ? 1 : 0);
            sh.setInt("uCityLights", cityLightsEnabled_ && p.name == "Earth" ? 1 : 0);
            const bool eclipsableBody = p.name == "Earth" || p.name == "Moon";
            const bool hasEclipseOccluder = system.bodies.size() > 9;
            sh.setInt("uEclipseEnabled",
                      eclipsableBody && hasEclipseOccluder && lightingEnabled_ &&
                              diffuseEnabled_ && eclipseVisible_
                          ? 1
                          : 0);
            if (eclipsableBody && hasEclipseOccluder) {
                const int occluderIndex = p.name == "Earth" ? 9 : 3;
                sh.setVec3("uOccluderPos", system.position(occluderIndex));
                sh.setFloat("uOccluderRadius",
                            system.bodies[occluderIndex].radius * system.displayScale);
            } else {
                sh.setVec3("uOccluderPos", glm::vec3(0.0f));
                sh.setFloat("uOccluderRadius", 0.0f);
            }
        } else {
            sh.setInt("uHasTexture", hasTexture ? 1 : 0);
            sh.setInt("uTexture", 0);
        }
        sh.setMat4("uModel", model);
        sh.setMat3("uNormalMat", glm::inverseTranspose(glm::mat3(model)));
        sphere_.draw();

        if (p.name == "Earth") {
            glm::mat4 atmosphereModel = glm::scale(model, glm::vec3(1.08f));
            atmosphereShader_.use();
            atmosphereShader_.setMat4("uView", view);
            atmosphereShader_.setMat4("uProj", proj);
            atmosphereShader_.setMat4("uModel", atmosphereModel);
            atmosphereShader_.setMat3("uNormalMat", glm::inverseTranspose(glm::mat3(atmosphereModel)));
            atmosphereShader_.setVec3("uViewPos", camPos);
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE);
            glDepthMask(GL_FALSE);
            sphere_.draw();
            glDepthMask(GL_TRUE);
            glDisable(GL_BLEND);
        }

        if (p.ring) {
            glm::mat4 ringModel = system.frame((int)i);
            if (sizeView_) {
                ringModel = glm::translate(glm::mat4(1.0f),
                                           glm::vec3((((int)i - 1) - 3.5f) * 5.2f, 0.0f, 0.0f));
            }
            ringModel = glm::rotate(ringModel, glm::radians(p.axialTilt), glm::vec3(0, 0, 1));
            ringShader_.use();
            ringShader_.setMat4("uView", view);
            ringShader_.setMat4("uProj", proj);
            ringShader_.setVec3("uViewPos", camPos);
            ringShader_.setVec3("uLightPos", lightingEnabled_ ? sunPos : camPos);
            ringShader_.setInt("uRingTexture", 2);
            textures_.bind("textures/2k_saturn_ring_alpha.png", 2);
            ringShader_.setMat4("uModel", ringModel);
            ringShader_.setMat3("uNormalMat", glm::inverseTranspose(glm::mat3(ringModel)));
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
            ringMesh_.draw();
            glDepthMask(GL_TRUE);
            glDisable(GL_BLEND);
        }
    }

    glPolygonMode(GL_FRONT_AND_BACK, GL_FILL);
    if (!sizeView_) {
        glm::mat4 cometModel = glm::scale(glm::mat4(1.0f), glm::vec3(system.displayScale));
        cometModel = glm::translate(cometModel, system.comet.position());
        cometModel = glm::scale(cometModel, glm::vec3(0.28f));
        sunShader_.use();
        sunShader_.setMat4("uView", view);
        sunShader_.setMat4("uProj", proj);
        sunShader_.setMat4("uModel", cometModel);
        sunShader_.setMat3("uNormalMat", glm::mat3(1.0f));
        sunShader_.setVec3("uViewPos", camPos);
        sunShader_.setVec3("uColor", glm::vec3(0.75f, 0.90f, 1.0f));
        sunShader_.setInt("uHasTexture", 0);
        sphere_.draw();
    }

    if (bloomEnabled_ && framebufferWidth > 0 && framebufferHeight > 0) {
        glDisable(GL_DEPTH_TEST);
        glBindFramebuffer(GL_FRAMEBUFFER, brightFbo_);
        glViewport(0, 0, bloomPassWidth_, bloomPassHeight_);
        glClear(GL_COLOR_BUFFER_BIT);
        bloomExtractShader_.use();
        bloomExtractShader_.setInt("uImage", 0);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, sceneColor_);
        glBindVertexArray(fullscreenVao_);
        glDrawArrays(GL_TRIANGLES, 0, 6);

        bool horizontal = true;
        bool firstPass = true;
        GLuint blurredTexture = brightColor_;
        bloomBlurShader_.use();
        bloomBlurShader_.setInt("uImage", 0);
        for (int pass = 0; pass < 6; ++pass) {
            const int target = horizontal ? 1 : 0;
            glBindFramebuffer(GL_FRAMEBUFFER, pingpongFbo_[target]);
            bloomBlurShader_.setInt("uHorizontal", horizontal ? 1 : 0);
            glActiveTexture(GL_TEXTURE0);
            glBindTexture(GL_TEXTURE_2D, firstPass ? brightColor_ : blurredTexture);
            glBindVertexArray(fullscreenVao_);
            glDrawArrays(GL_TRIANGLES, 0, 6);
            blurredTexture = pingpongColor_[target];
            horizontal = !horizontal;
            firstPass = false;
        }

        glBindFramebuffer(GL_FRAMEBUFFER, 0);
        glViewport(0, 0, framebufferWidth, framebufferHeight);
        glClear(GL_COLOR_BUFFER_BIT);
        bloomCompositeShader_.use();
        bloomCompositeShader_.setInt("uScene", 0);
        bloomCompositeShader_.setInt("uBloom", 1);
        glActiveTexture(GL_TEXTURE0);
        glBindTexture(GL_TEXTURE_2D, sceneColor_);
        glActiveTexture(GL_TEXTURE1);
        glBindTexture(GL_TEXTURE_2D, blurredTexture);
        glBindVertexArray(fullscreenVao_);
        glDrawArrays(GL_TRIANGLES, 0, 6);
        glBindVertexArray(0);
        glActiveTexture(GL_TEXTURE0);
        glEnable(GL_DEPTH_TEST);
    }
}
