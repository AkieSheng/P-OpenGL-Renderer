#pragma once
#include <string>

class Texture2D
{
public:
    Texture2D() = default;
    explicit Texture2D(const std::string& path);
    ~Texture2D();

    Texture2D(const Texture2D&) = delete;
    Texture2D& operator=(const Texture2D&) = delete;

    Texture2D(Texture2D&& other) noexcept;
    Texture2D& operator=(Texture2D&& other) noexcept;

    bool LoadFromFile(const std::string& path, bool flipY = true);

    void Bind(unsigned int slot = 0) const;
    static void Unbind(unsigned int slot = 0);

    unsigned int ID() const { return m_ID; }
    int Width() const { return m_Width; }
    int Height() const { return m_Height; }

private:
    unsigned int m_ID = 0;
    int m_Width = 0;
    int m_Height = 0;
    int m_Channels = 0;
};