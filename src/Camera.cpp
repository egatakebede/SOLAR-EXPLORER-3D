#include "Camera.h"

#include <glm/gtc/matrix_transform.hpp>

#include <algorithm>
#include <cmath>

void Camera::reset() {
    target = glm::vec3(0.0f);
    yaw = -35.0f;
    pitch = 28.0f;
    distance = 72.0f;
}

void Camera::rotate(float dx, float dy) {
    yaw += dx * 0.30f;
    pitch += dy * 0.30f;
    pitch = std::clamp(pitch, -89.0f, 89.0f);  // stop before flipping over the pole
}

void Camera::zoom(float steps) {
    // Each step changes the distance by 10%, so zooming feels the same near and far.
    distance *= std::pow(0.90f, steps);
    distance = std::clamp(distance, 2.0f, 400.0f);
}

glm::vec3 Camera::position() const {
    const float y = glm::radians(yaw);
    const float p = glm::radians(pitch);
    return target + distance * glm::vec3(std::cos(p) * std::sin(y), std::sin(p),
                                         std::cos(p) * std::cos(y));
}

glm::mat4 Camera::view() const {
    return glm::lookAt(position(), target, glm::vec3(0.0f, 1.0f, 0.0f));
}

glm::mat4 Camera::projection(float aspect) const {
    if (orthographic) {
        const float height = distance * 0.65f;
        return glm::ortho(-height * aspect, height * aspect, -height, height, nearPlane, farPlane);
    }
    return glm::perspective(glm::radians(fovDegrees), aspect, nearPlane, farPlane);
}

void Camera::moveToward(const glm::vec3& destinationTarget, float destinationDistance, float dt) {
    const float blend = 1.0f - std::exp(-4.0f * dt);
    target = glm::mix(target, destinationTarget, blend);
    distance += (destinationDistance - distance) * blend;
}

void Camera::pan(float dx, float dy) {
    const glm::vec3 forward = glm::normalize(target - position());
    const glm::vec3 right = glm::normalize(glm::cross(forward, glm::vec3(0, 1, 0)));
    const glm::vec3 up = glm::cross(right, forward);
    const float scale = distance * 0.0015f;
    target += (-dx * right + dy * up) * scale;
}
