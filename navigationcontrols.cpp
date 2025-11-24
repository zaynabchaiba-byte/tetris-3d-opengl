#include "navigationcontrols.h"
#include "imgui/imgui.h"

NavigationControls::NavigationControls(GLFWwindow *window, Camera *camera)
    : Controls(window, camera), lastPosCursor(-1,-1)
{
    glfwSetInputMode(window, GLFW_CURSOR, GLFW_CURSOR_NORMAL);
}

void NavigationControls::update(float deltaTime, Shader *shader)
{
    // Gestion souris
    int state = glfwGetMouseButton(m_Window, GLFW_MOUSE_BUTTON_LEFT);
    double xpos, ypos;
    glfwGetCursorPos(m_Window, &xpos, &ypos);

    if(state == GLFW_PRESS){
        if (lastPosCursor.x != -1){
            m_Camera->horizontalAngle += mouseSpeed * deltaTime * float( xpos-lastPosCursor.x );
            m_Camera->verticalAngle   += mouseSpeed * deltaTime * float( ypos-lastPosCursor.y );
        }
        lastPosCursor.x = xpos;
        lastPosCursor.y = ypos;
    }
    else{
        lastPosCursor = glm::vec2(-1,-1);
    }

    // Vecteurs direction
    glm::vec3 direction(
        cos(m_Camera->verticalAngle) * sin(m_Camera->horizontalAngle),
        sin(m_Camera->verticalAngle),
        cos(m_Camera->verticalAngle) * cos(m_Camera->horizontalAngle)
        );

    // Right vector
    glm::vec3 right = glm::vec3(
        sin(m_Camera->horizontalAngle - 3.14f/2.0f),
        0,
        cos(m_Camera->horizontalAngle - 3.14f/2.0f)
        );

    // Up vector
    glm::vec3 up = glm::cross(right, direction);

    // Déplacements clavier
    if (glfwGetKey(m_Window, GLFW_KEY_W) == GLFW_PRESS){
        m_Camera->position += direction * deltaTime * speed;
    }
    if (glfwGetKey(m_Window, GLFW_KEY_S) == GLFW_PRESS){
        m_Camera->position -= direction * deltaTime * speed;
    }
    if (glfwGetKey(m_Window, GLFW_KEY_D) == GLFW_PRESS){
        m_Camera->position += right * deltaTime * speed;
    }
    if (glfwGetKey(m_Window, GLFW_KEY_A) == GLFW_PRESS){
        m_Camera->position -= right * deltaTime * speed;
    }
    if (glfwGetKey(m_Window, GLFW_KEY_SPACE) == GLFW_PRESS){
        m_Camera->position += up * deltaTime * speed;
    }
    if (glfwGetKey(m_Window, GLFW_KEY_LEFT_SHIFT) == GLFW_PRESS){
        m_Camera->position -= up * deltaTime * speed;
    }
}
