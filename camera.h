#ifndef CAMERA_H
#define CAMERA_H

#include <glm/glm.hpp>

class Camera
{
public:
    Camera(int width, int height);

    void computeMatrices(int width, int height);
    glm::mat4 getViewMatrix() const { return viewMatrix; }
    glm::mat4 getProjectionMatrix() const { return projectionMatrix; }

    // Variables publiques
    glm::vec3 position;
    float horizontalAngle;
    float verticalAngle;
    float initialFoV;

private:
    glm::mat4 viewMatrix;
    glm::mat4 projectionMatrix;
};

#endif
