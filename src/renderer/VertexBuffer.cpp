#include "renderer/VertexBuffer.h"
#include <glad/glad.h>
#include <utility>

VertexBuffer::VertexBuffer(const void* data, uint32_t sizeBytes, uint32_t usage)
{
    glGenBuffers(1, &m_ID);
    glBindBuffer(GL_ARRAY_BUFFER, m_ID);
    glBufferData(GL_ARRAY_BUFFER, sizeBytes, data, usage);
}

VertexBuffer::~VertexBuffer()
{
    if (m_ID)
        glDeleteBuffers(1, &m_ID);
}

VertexBuffer::VertexBuffer(VertexBuffer&& other) noexcept
{
    m_ID = other.m_ID;
    other.m_ID = 0;
}

VertexBuffer& VertexBuffer::operator=(VertexBuffer&& other) noexcept
{
    if (this != &other)
    {
        if (m_ID) glDeleteBuffers(1, &m_ID);
        m_ID = other.m_ID;
        other.m_ID = 0;
    }
    return *this;
}

void VertexBuffer::Bind() const
{
    glBindBuffer(GL_ARRAY_BUFFER, m_ID);
}

void VertexBuffer::Unbind()
{
    glBindBuffer(GL_ARRAY_BUFFER, 0);
}