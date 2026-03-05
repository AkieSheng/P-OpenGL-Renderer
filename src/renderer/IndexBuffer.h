#pragma once
#include <cstdint>

class IndexBuffer
{
public:
    IndexBuffer(const uint32_t* indices, uint32_t count, uint32_t usage /*GL_STATIC_DRAW*/);
    ~IndexBuffer();

    IndexBuffer(const IndexBuffer&) = delete;
    IndexBuffer& operator=(const IndexBuffer&) = delete;

    IndexBuffer(IndexBuffer&& other) noexcept;
    IndexBuffer& operator=(IndexBuffer&& other) noexcept;

    void Bind() const;
    static void Unbind();

    uint32_t Count() const { return m_Count; }
    unsigned int ID() const { return m_ID; }

private:
    unsigned int m_ID = 0;
    uint32_t m_Count = 0;
};