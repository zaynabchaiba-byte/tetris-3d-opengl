#ifndef CONTROLS_H
#define CONTROLS_H

#include <GLFW/glfw3.h>
#include "camera.h"
#include "shader.h"

class Controls
{
public:
    Controls(GLFWwindow *window, Camera *camera);
    virtual ~Controls() {}
    virtual void update(float deltaTime, Shader *shader) = 0;

protected:
    GLFWwindow *m_Window;
    Camera *m_Camera;
    float speed = 5.0f;
};

#endif // CONTROLS_H
