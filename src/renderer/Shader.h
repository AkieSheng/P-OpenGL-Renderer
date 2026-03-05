#pragma once
#include <string>
#include <glm/glm.hpp>

class Shader
{
public:
    Shader() = default;
    Shader(const std::string& vertexPath, const std::string& fragmentPath);
    ~Shader();

    Shader(const Shader&) = delete;
    Shader& operator=(const Shader&) = delete;

    Shader(Shader&& other) noexcept;
    Shader& operator=(Shader&& other) noexcept;

    bool LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath);

    void Bind() const;
    static void Unbind();

    unsigned int ID() const { return m_Program; }

    // uniform helpers
    void SetInt(const char* name, int v) const;
    void SetFloat(const char* name, float v) const;
    void SetVec3(const char* name, const glm::vec3& v) const;
    void SetMat4(const char* name, const glm::mat4& m) const;

private:
    static std::string ReadTextFile(const std::string& path);
    static unsigned int CompileStage(unsigned int type, const std::string& source);
    static bool CheckProgramLink(unsigned int program);

private:
    unsigned int m_Program = 0;
};