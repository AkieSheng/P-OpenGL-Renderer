#include "renderer/IndexBuffer.h"
#include <glad/glad.h>

IndexBuffer::IndexBuffer(const uint32_t* indices, uint32_t count, uint32_t usage)
    : m_Count(count)
{
    glGenBuffers(1, &m_ID);
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID);
    glBufferData(GL_ELEMENT_ARRAY_BUFFER, sizeof(uint32_t) * count, indices, usage);
}

IndexBuffer::~IndexBuffer()
{
    if (m_ID)
        glDeleteBuffers(1, &m_ID);
}

IndexBuffer::IndexBuffer(IndexBuffer&& other) noexcept
{
    m_ID = other.m_ID;
    m_Count = other.m_Count;
    other.m_ID = 0;
    other.m_Count = 0;
}

IndexBuffer& IndexBuffer::operator=(IndexBuffer&& other) noexcept
{
    if (this != &other)
    {
        if (m_ID) glDeleteBuffers(1, &m_ID);
        m_ID = other.m_ID;
        m_Count = other.m_Count;
        other.m_ID = 0;
        other.m_Count = 0;
    }
    return *this;
}

void IndexBuffer::Bind() const
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, m_ID);
}

void IndexBuffer::Unbind()
{
    glBindBuffer(GL_ELEMENT_ARRAY_BUFFER, 0);
}