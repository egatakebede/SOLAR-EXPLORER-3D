#pragma once
#include <glm/glm.hpp>

// An orbit camera: it looks at a target point from a distance, and the mouse
// moves it around that point on a sphere.
class Camera {
public:
    Camera() { reset(); }

    void reset();
    void rotate(float dxPixels, float dyPixels);  // left mouse drag
    void pan(float dxPixels, float dyPixels);     // right mouse drag
    void zoom(float scrollSteps);                 // mouse wheel

    glm::vec3 position() const;
    glm::mat4 view() const;
    glm::mat4 projection(float aspect) const;

    void moveToward(const glm::vec3& destinationTarget, float destinationDistance, float dt);
    bool orthographic = false;

    glm::vec3 target{0.0f};
    float yaw = 0.0f;       // degrees, around the vertical axis
    float pitch = 0.0f;     // degrees, above (+) or below (-) the orbit plane
    float distance = 30.0f;

    float fovDegrees = 45.0f;
    float nearPlane = 0.1f;
    float farPlane = 1000.0f;
};
