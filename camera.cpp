#include "camera.h"
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

Camera::Camera(int width, int height)
    : position(0, 0, 5), horizontalAngle(3.14f), verticalAngle(0.0f), initialFoV(45.0f)
{
    computeMatrices(width, height);
}

void Camera::computeMatrices(int width, int height)
{
    // Direction vector
    glm::vec3 direction(
        cos(verticalAngle) * sin(horizontalAngle),
        sin(verticalAngle),
        cos(verticalAngle) * cos(horizontalAngle)
        );

    // Right vector
    glm::vec3 right = glm::vec3(
        sin(horizontalAngle - 3.14f/2.0f),
        0,
        cos(horizontalAngle - 3.14f/2.0f)
        );

    // Up vector
    glm::vec3 up = glm::cross(right, direction);

    // Projection matrix
    projectionMatrix = glm::perspective(glm::radians(initialFoV), (float)width/(float)height, 0.1f, 100.0f);

    // View matrix
    viewMatrix = glm::lookAt(
        position,
        position + direction,
        up
        );
}
