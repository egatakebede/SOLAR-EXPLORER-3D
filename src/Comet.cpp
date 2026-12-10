#include "Comet.h"

#include <cmath>

Comet::Comet()
    : controlPoints{{
        glm::vec3(-38.0f, 2.0f, -15.0f),
        glm::vec3(-12.0f, 12.0f, 25.0f),
        glm::vec3(38.0f, -8.0f, 18.0f),
        glm::vec3(18.0f, 4.0f, -28.0f)
      }} {}

void Comet::update(float dt) {
    t = std::fmod(t + speed * dt, 1.0f);
    if (t < 0.0f) t += 1.0f;
}

void Comet::reset() { t = 0.0f; }

glm::vec3 Comet::position() const {
    const float scaled = t * static_cast<float>(controlPoints.size());
    const int segment = static_cast<int>(scaled) % static_cast<int>(controlPoints.size());
    const float u = scaled - std::floor(scaled);
    const glm::vec3& p0 = controlPoints[(segment + 3) % 4];
    const glm::vec3& p1 = controlPoints[segment];
    const glm::vec3& p2 = controlPoints[(segment + 1) % 4];
    const glm::vec3& p3 = controlPoints[(segment + 2) % 4];
    const float u2 = u * u;
    const float u3 = u2 * u;
    return 0.5f * ((2.0f * p1) + (-p0 + p2) * u +
                   (2.0f * p0 - 5.0f * p1 + 4.0f * p2 - p3) * u2 +
                   (-p0 + 3.0f * p1 - 3.0f * p2 + p3) * u3);
}
