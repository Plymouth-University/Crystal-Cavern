// Camera.h - First person camera stores position/orientation and builds the view matrix
#pragma once
#include <glm/glm.hpp>

// Directions the camera can move in
enum class CameraMove { Forward, Backward, Left, Right };

class Camera
{
public:
    // Start position of the camera in world space
    Camera(glm::vec3 startPosition = glm::vec3(0.0f, 0.0f, 3.0f));

    // Returns the view matrix for the current position and direction
    glm::mat4 GetViewMatrix() const;

    // Moves the camera, deltaTime keeps speed consistent across frame rates
    void Move(CameraMove direction, float deltaTime);

    // Rotates the camera using the mouse movement since the last event
    void Rotate(float xOffset, float yOffset);

    glm::vec3 GetPosition() const { return position; }

private:
    // Recalculates the front vector from yaw and pitch
    void UpdateDirection();

    glm::vec3 position;     // Where the camera is
    glm::vec3 front;        // Direction the camera faces
    glm::vec3 up;           // World up direction
    float yaw;              // Left/right angle in degrees
    float pitch;            // Up/down angle in degrees
    float moveSpeed;        // Units moved per second
    float sensitivity;      // Mouse turning speed
};