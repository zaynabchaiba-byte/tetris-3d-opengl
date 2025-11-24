#include <iostream>
#include <GL/glew.h>
#include <GLFW/glfw3.h>
#include <glm/glm.hpp>
#include <vector>
#include <string>

#include "vertexbuffer.h"
#include "vertexarray.h"
#include "shader.h"
#include "renderer.h"
#include "camera.h"
#include "object.h"
#include "tetrisgame.h"

using namespace std;


void framebuffer_size_callback(GLFWwindow* window, int width, int height) {
    glViewport(0, 0, width, height);
    cout << "Fenêtre redimensionnée : " << width << " x " << height << endl;
}

int main() {
    string path = "/home/zaynab/OGZ";


    if(!glfwInit()) {
        fprintf(stderr, "Failed to initialize GLFW\n");
        return -1;
    }

    glfwWindowHint(GLFW_SAMPLES, 4);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);


    int width = 800, height = 600;
    GLFWwindow* window = glfwCreateWindow(width, height, "Tetris 3D", NULL, NULL);

    if (window == NULL) {
        fprintf(stderr, "Erreur lors de la création de la fenêtre\n");
        glfwTerminate();
        return -1;
    }

    glfwMakeContextCurrent(window);
    glfwSwapInterval(1);


    glfwSetFramebufferSizeCallback(window, framebuffer_size_callback);

    // Récupérer la taille réelle du framebuffer
    glfwGetFramebufferSize(window, &width, &height);
    cout << "Taille initiale du framebuffer : " << width << " x " << height << endl;


    glewExperimental = true;
    if (glewInit() != GLEW_OK) {
        fprintf(stderr, "Erreur lors de l'initialisation de GLEW\n");
        return -1;
    }


    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);
    glClearColor(0.08f, 0.08f, 0.16f, 1.0f);


    Renderer renderer;
    VertexArray va;
    va.Bind();

    Shader shader(path + "/shaders/SimpleVertexShader.vert",
                  path + "/shaders/SimpleFragmentShader.frag");
    shader.Bind();


    Camera cam(width, height);
    cam.position = glm::vec3(4.5f, 6.5f, 28.0f);
    cam.horizontalAngle = 3.14f;
    cam.verticalAngle = -0.12f;
    cam.initialFoV = 48.0f;
    cam.computeMatrices(width, height);


    TetrisGame tetris;


    float lastTime = glfwGetTime();


    bool keyAPressed = false;
    bool keyEPressed = false;
    bool keySPressed = false;
    bool keyRPressed = false;

    while(glfwGetKey(window, GLFW_KEY_ESCAPE) != GLFW_PRESS &&
           !glfwWindowShouldClose(window)) {


        int currentWidth, currentHeight;
        glfwGetFramebufferSize(window, &currentWidth, &currentHeight);


        static int lastWidth = currentWidth, lastHeight = currentHeight;
        if (currentWidth != lastWidth || currentHeight != lastHeight) {
            width = currentWidth;
            height = currentHeight;
            lastWidth = currentWidth;
            lastHeight = currentHeight;
            cout << "Mise à jour caméra : " << width << " x " << height << endl;
        }

        float currentTime = glfwGetTime();
        float deltaTime = currentTime - lastTime;
        lastTime = currentTime;


        int aState = glfwGetKey(window, GLFW_KEY_A);
        int eState = glfwGetKey(window, GLFW_KEY_E);
        int sState = glfwGetKey(window, GLFW_KEY_S);
        int rState = glfwGetKey(window, GLFW_KEY_R);

        // Touche A (gauche)
        if(aState == GLFW_PRESS && !keyAPressed) {
            tetris.moveLeft();
            keyAPressed = true;
        }
        if(aState == GLFW_RELEASE) {
            keyAPressed = false;
        }

        // Touche E (droite)
        if(eState == GLFW_PRESS && !keyEPressed) {
            tetris.moveRight();
            keyEPressed = true;
        }
        if(eState == GLFW_RELEASE) {
            keyEPressed = false;
        }

        // Touche S (descendre)
        if(sState == GLFW_PRESS && !keySPressed) {
            tetris.moveDown();
            keySPressed = true;
        }
        if(sState == GLFW_RELEASE) {
            keySPressed = false;
        }

        // Touche R (rotation)
        if(rState == GLFW_PRESS && !keyRPressed) {
            tetris.rotate();
            keyRPressed = true;
        }
        if(rState == GLFW_RELEASE) {
            keyRPressed = false;
        }


        tetris.update(deltaTime);


        cam.computeMatrices(width, height);


        renderer.Clear();


        auto objects = tetris.createRenderingObjects();

        for(auto* obj : objects) {

            glm::mat4 m = obj->getModelMatrix();
            glm::mat4 v = cam.getViewMatrix();
            glm::mat4 p = cam.getProjectionMatrix();
            glm::mat4 mvp = p * v * m;

            shader.setUniformMat4f("MVP", mvp);
            shader.setUniform3fv("objectColor", obj->color);

            renderer.Draw(va, *obj, shader);
            delete obj;
        }

        glfwSwapBuffers(window);
        glfwPollEvents();
    }

    glfwTerminate();
    return 0;
}
