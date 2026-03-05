#pragma once
#include <cstdint>

class VertexArray
{
public:
    VertexArray();
    ~VertexArray();

    VertexArray(const VertexArray&) = delete;
    VertexArray& operator=(const VertexArray&) = delete;

    VertexArray(VertexArray&& other) noexcept;
    VertexArray& operator=(VertexArray&& other) noexcept;

    void Bind() const;
    static void Unbind();

    unsigned int ID() const { return m_ID; }

    // 布局：位置/法线/UV
    static void EnableAttrib(uint32_t index, int size, uint32_t type, bool normalized,
        int strideBytes, const void* offsetBytes);

private:
    unsigned int m_ID = 0;
};