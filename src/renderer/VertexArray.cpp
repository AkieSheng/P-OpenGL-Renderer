#include "renderer/VertexArray.h"
#include <glad/glad.h>

VertexArray::VertexArray()
{
    glGenVertexArrays(1, &m_ID);
}

VertexArray::~VertexArray()
{
    if (m_ID)
        glDeleteVertexArrays(1, &m_ID);
}

VertexArray::VertexArray(VertexArray&& other) noexcept
{
    m_ID = other.m_ID;
    other.m_ID = 0;
}

VertexArray& VertexArray::operator=(VertexArray&& other) noexcept
{
    if (this != &other)
    {
        if (m_ID) glDeleteVertexArrays(1, &m_ID);
        m_ID = other.m_ID;
        other.m_ID = 0;
    }
    return *this;
}

void VertexArray::Bind() const
{
    glBindVertexArray(m_ID);
}

void VertexArray::Unbind()
{
    glBindVertexArray(0);
}

void VertexArray::EnableAttrib(uint32_t index, int size, uint32_t type, bool normalized,
    int strideBytes, const void* offsetBytes)
{
    glEnableVertexAttribArray(index);
    glVertexAttribPointer(index, size, type, normalized ? GL_TRUE : GL_FALSE, strideBytes, offsetBytes);
}