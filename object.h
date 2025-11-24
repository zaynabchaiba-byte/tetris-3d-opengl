#ifndef OBJECT_H
#define OBJECT_H

#include <vector>
#include <glm/glm.hpp>
#include "vertexbuffer.h"

class Object
{
public:
    Object(std::vector<glm::vec3> vertices);
    ~Object();
    void Bind() const;
    void Unbind() const;
    void Draw() const;
    glm::vec3 position;
    glm::vec3 rotationAngles;
    glm::vec3 color;

    glm::mat4 getModelMatrix();

private:
    VertexBuffer *m_vb;
};

#endif
