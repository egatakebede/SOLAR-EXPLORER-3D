#pragma once

#include <glm/glm.hpp>
#include <array>

class Comet {
public:
    Comet();
    void update(float dt);
    void reset();
    glm::vec3 position() const;

private:
    float t = 0.0f;
    float speed = 0.055f;
    std::array<glm::vec3, 4> controlPoints;
};
