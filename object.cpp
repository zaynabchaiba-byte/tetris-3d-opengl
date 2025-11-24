#include "object.h"
#include "renderer.h"
#include "glm/gtx/transform.hpp"

Object::Object(std::vector<glm::vec3> vertices)
    : m_vb(nullptr), position(0,0,0), rotationAngles(0,0,0), color(1.0f, 1.0f, 1.0f)
{
    m_vb = new VertexBuffer(vertices);
}

Object::~Object()
{
    delete m_vb;
}

void Object::Bind() const
{
    m_vb->Bind(0);
}

void Object::Unbind() const
{
    m_vb->Unbind();
}

void Object::Draw() const
{
    GLCall(glDrawArrays(GL_TRIANGLES, 0, m_vb->getCount()));
}

glm::mat4 Object::getModelMatrix()
{

    return glm::translate(glm::mat4(1.0f), position);
}
