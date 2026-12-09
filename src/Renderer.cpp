#include "Renderer.h"

#include <glm/gtc/matrix_inverse.hpp>
#include <glm/gtc/matrix_transform.hpp>
#include <random>
#include <vector>

void Renderer::init() {
    planetShader_ = Shader("body.vert", "planet.frag");
    sunShader_ = Shader("body.vert", "sun.frag");
    atmosphereShader_ = Shader("body.vert", "atmosphere.frag");
    sphere_ = Mesh::sphere();
    ringMesh_ = Mesh::ring(2.05f, 3.25f);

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
}

void Renderer::shutdown() {
    sphere_.destroy();
    ringMesh_.destroy();
    glDeleteBuffers(1, &orbitVbo_);
    glDeleteVertexArrays(1, &orbitVao_);
    glDeleteBuffers(1, &starVbo_);
    glDeleteVertexArrays(1, &starVao_);
}

void Renderer::render(const SolarSystem& system, const Camera& camera, float aspect) {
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
    glBindVertexArray(starVao_);
    glDrawArrays(GL_POINTS, 0, starVertexCount_);
    glBindVertexArray(0);
    glEnable(GL_DEPTH_TEST);

    if (orbitsVisible_) {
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

        if (orbitVao_ == 0) {
            std::vector<float> vertices;
            for (size_t i = 1; i < system.bodies.size(); ++i) {
                const Planet& p = system.bodies[i];
                if (p.parent != system.sunIndex) continue;
                for (int j = 0; j < 128; ++j) {
                    float a = 6.2831853f * (float)j / 128.0f;
                    vertices.insert(vertices.end(), {p.orbitRadius * std::cos(a), 0.0f,
                                                     p.orbitRadius * std::sin(a),
                                                     0.0f, 1.0f, 0.0f, 0.0f, 0.0f});
                }
            }
            orbitVertexCount_ = (GLsizei)vertices.size() / 8;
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
        for (size_t i = 1; i < system.bodies.size(); ++i) {
            if (system.bodies[i].parent != system.sunIndex) continue;
            glDrawArrays(GL_LINE_LOOP, (GLint)((i - 1) * 128), 128);
        }
        glBindVertexArray(0);
        glEnable(GL_DEPTH_TEST);
    }

    for (size_t i = 0; i < system.bodies.size(); ++i) {
        const Planet& p = system.bodies[i];
        const glm::mat4 model = system.model((int)i);
        const Shader& sh = p.emissive ? sunShader_ : planetShader_;

        sh.use();
        sh.setMat4("uView", view);
        sh.setMat4("uProj", proj);
        sh.setVec3("uViewPos", camPos);
        sh.setVec3("uColor", p.color);
        if (!p.emissive) {
            sh.setVec3("uLightPos", lightingEnabled_ ? sunPos : camPos);
            sh.setFloat("uAmbient", lightingEnabled_ ? 0.06f : 0.75f);
            sh.setInt("uChecker", texturesEnabled_ ? 1 : 1);
            sh.setInt("uClouds", p.name == "Earth" ? 1 : 0);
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
            ringModel = glm::rotate(ringModel, glm::radians(p.axialTilt), glm::vec3(0, 0, 1));
            planetShader_.use();
            planetShader_.setMat4("uView", view);
            planetShader_.setMat4("uProj", proj);
            planetShader_.setVec3("uViewPos", camPos);
            planetShader_.setVec3("uColor", glm::vec3(0.78f, 0.68f, 0.48f));
            planetShader_.setVec3("uLightPos", lightingEnabled_ ? sunPos : camPos);
            planetShader_.setFloat("uAmbient", 0.42f);
            planetShader_.setInt("uChecker", 0);
            planetShader_.setMat4("uModel", ringModel);
            planetShader_.setMat3("uNormalMat", glm::inverseTranspose(glm::mat3(ringModel)));
            glEnable(GL_BLEND);
            glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
            glDepthMask(GL_FALSE);
            ringMesh_.draw();
            glDepthMask(GL_TRUE);
            glDisable(GL_BLEND);
        }
    }

    glm::mat4 cometModel = glm::translate(glm::mat4(1.0f), system.comet.position());
    cometModel = glm::scale(cometModel, glm::vec3(0.28f));
    sunShader_.use();
    sunShader_.setMat4("uView", view);
    sunShader_.setMat4("uProj", proj);
    sunShader_.setMat4("uModel", cometModel);
    sunShader_.setMat3("uNormalMat", glm::mat3(1.0f));
    sunShader_.setVec3("uViewPos", camPos);
    sunShader_.setVec3("uColor", glm::vec3(0.75f, 0.90f, 1.0f));
    sphere_.draw();
}
