#include "renderer/Texture.h"

#include <iostream>
#include <utility>

#include <glad/glad.h>

// stb_image
#define STB_IMAGE_IMPLEMENTATION
#include <stb_image.h>

Texture2D::Texture2D(const std::string& path)
{
    LoadFromFile(path, true);
}

Texture2D::~Texture2D()
{
    if (m_ID)
        glDeleteTextures(1, &m_ID);
}

Texture2D::Texture2D(Texture2D&& other) noexcept
{
    m_ID = other.m_ID;
    m_Width = other.m_Width;
    m_Height = other.m_Height;
    m_Channels = other.m_Channels;

    other.m_ID = 0;
    other.m_Width = other.m_Height = other.m_Channels = 0;
}

Texture2D& Texture2D::operator=(Texture2D&& other) noexcept
{
    if (this != &other)
    {
        if (m_ID) glDeleteTextures(1, &m_ID);

        m_ID = other.m_ID;
        m_Width = other.m_Width;
        m_Height = other.m_Height;
        m_Channels = other.m_Channels;

        other.m_ID = 0;
        other.m_Width = other.m_Height = other.m_Channels = 0;
    }
    return *this;
}

bool Texture2D::LoadFromFile(const std::string& path, bool flipY)
{
    if (flipY) stbi_set_flip_vertically_on_load(1);
    else stbi_set_flip_vertically_on_load(0);

    unsigned char* data = stbi_load(path.c_str(), &m_Width, &m_Height, &m_Channels, 0);
    if (!data)
    {
        std::cerr << "[Texture] Failed to load: " << path << "\n";
        return false;
    }

    GLenum internalFormat = GL_RGB8;
    GLenum dataFormat = GL_RGB;
    if (m_Channels == 4)
    {
        internalFormat = GL_RGBA8;
        dataFormat = GL_RGBA;
    }
    else if (m_Channels == 3)
    {
        internalFormat = GL_RGB8;
        dataFormat = GL_RGB;
    }
    else
    {
        std::cerr << "[Texture] Unsupported channels: " << m_Channels << "\n";
        stbi_image_free(data);
        return false;
    }

    if (!m_ID)
        glGenTextures(1, &m_ID);

    glBindTexture(GL_TEXTURE_2D, m_ID);
    glTexImage2D(GL_TEXTURE_2D, 0, internalFormat, m_Width, m_Height, 0, dataFormat, GL_UNSIGNED_BYTE, data);
    glGenerateMipmap(GL_TEXTURE_2D);

    // 采样参数（用了基础版）
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_LINEAR_MIPMAP_LINEAR);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_LINEAR);

    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_REPEAT);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_REPEAT);

    stbi_image_free(data);
    return true;
}

void Texture2D::Bind(unsigned int slot) const
{
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, m_ID);
}

void Texture2D::Unbind(unsigned int slot)
{
    glActiveTexture(GL_TEXTURE0 + slot);
    glBindTexture(GL_TEXTURE_2D, 0);
}