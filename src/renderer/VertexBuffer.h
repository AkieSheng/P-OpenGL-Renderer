#pragma once
#include <cstdint>

class VertexBuffer
{
public:
    VertexBuffer(const void* data, uint32_t sizeBytes, uint32_t usage /*GL_STATIC_DRAW...*/);
    ~VertexBuffer();

    VertexBuffer(const VertexBuffer&) = delete;
    VertexBuffer& operator=(const VertexBuffer&) = delete;

    VertexBuffer(VertexBuffer&& other) noexcept;
    VertexBuffer& operator=(VertexBuffer&& other) noexcept;

    void Bind() const;
    static void Unbind();

    unsigned int ID() const { return m_ID; }

private:
    unsigned int m_ID = 0;
};