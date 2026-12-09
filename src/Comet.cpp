#include "Comet.h"

Comet::Comet()
    : controlPoints{{
        glm::vec3(-38.0f, 2.0f, -15.0f),
        glm::vec3(-12.0f, 12.0f, 25.0f),
        glm::vec3(38.0f, -8.0f, 18.0f),
        glm::vec3(18.0f, 4.0f, -28.0f)
      }} {}

void Comet::update(float dt) {
    t += speed * dt;
    if (t > 1.0f) t -= 1.0f;
}

void Comet::reset() { t = 0.0f; }

glm::vec3 Comet::position() const {
    float u = 1.0f - t;
    glm::vec3 p01 = u * controlPoints[0] + t * controlPoints[1];
    glm::vec3 p12 = u * controlPoints[1] + t * controlPoints[2];
    glm::vec3 p23 = u * controlPoints[2] + t * controlPoints[3];
    glm::vec3 p012 = u * p01 + t * p12;
    glm::vec3 p123 = u * p12 + t * p23;
    return u * p012 + t * p123;
}
