#include "Camera.h"
#include <glm/gtc/matrix_transform.hpp>

// Set default orientation (looking down -Z) and speeds
Camera::Camera(glm::vec3 startPosition)
    : position(startPosition), front(0.0f, 0.0f, -1.0f), up(0.0f, 1.0f, 0.0f),
    yaw(-90.0f), pitch(0.0f), moveSpeed(2.0f), sensitivity(0.1f)
{
}

// View matrix looks from the camera position toward position + front
glm::mat4 Camera::GetViewMatrix() const
{
    return glm::lookAt(position, position + front, up);
}

// WASD movement along the facing direction and its sideways (right) direction
void Camera::Move(CameraMove direction, float deltaTime)
{
    float distance = moveSpeed * deltaTime;
    glm::vec3 right = glm::normalize(glm::cross(front, up));

    if (direction == CameraMove::Forward)  position += front * distance;
    if (direction == CameraMove::Backward) position -= front * distance;
    if (direction == CameraMove::Left)     position -= right * distance;
    if (direction == CameraMove::Right)    position += right * distance;
}

// Mouse look: adjust yaw/pitch and clamp pitch to avoid flipping
void Camera::Rotate(float xOffset, float yOffset)
{
    yaw += xOffset * sensitivity;
    pitch += yOffset * sensitivity;

    if (pitch > 89.0f)  pitch = 89.0f;
    if (pitch < -89.0f) pitch = -89.0f;

    UpdateDirection();
}

// Turn yaw and pitch angles into a direction vector
void Camera::UpdateDirection()
{
    glm::vec3 direction;
    direction.x = cos(glm::radians(yaw)) * cos(glm::radians(pitch));
    direction.y = sin(glm::radians(pitch));
    direction.z = sin(glm::radians(yaw)) * cos(glm::radians(pitch));
    front = glm::normalize(direction);
}