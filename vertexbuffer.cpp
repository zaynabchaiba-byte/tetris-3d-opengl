#include "vertexbuffer.h"

#include "renderer.h"

unsigned int VertexBuffer::getSize() const
{
    return size;
}

unsigned int VertexBuffer::getCount() const
{
    return count;
}

VertexBuffer::VertexBuffer(const std::vector<glm::vec3> &data): size(data.size()*sizeof(glm::vec3))
{
    count = size/sizeof(data[0]);
    GLCall(glGenBuffers(1, &m_rendererID));
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, m_rendererID));
    GLCall(glBufferData(GL_ARRAY_BUFFER,size, &data[0], GL_STATIC_DRAW));
}

VertexBuffer::~VertexBuffer() {
    GLCall(glDeleteBuffers(1,&m_rendererID));
}

void VertexBuffer::Bind(int index) const{
    GLCall(glEnableVertexAttribArray(index));
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, m_rendererID));
    GLCall(glVertexAttribPointer(
        index,
        3,
        GL_FLOAT,
        GL_FALSE,
        0,
        (void*)0
        ));
}

void VertexBuffer::Unbind() const{
    GLCall(glBindBuffer(GL_ARRAY_BUFFER, 0));
}
