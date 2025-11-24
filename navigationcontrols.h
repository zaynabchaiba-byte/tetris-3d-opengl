#ifndef NAVIGATIONCONTROLS_H
#define NAVIGATIONCONTROLS_H

#include "controls.h"
#include <glm/glm.hpp>

class NavigationControls : public Controls
{
public:
    NavigationControls(GLFWwindow* window, Camera *camera);
    void update(float deltaTime, Shader *shader);

private:
    glm::vec2 lastPosCursor;
    float mouseSpeed = 0.02f;
};

#endif // NAVIGATIONCONTROLS_H
