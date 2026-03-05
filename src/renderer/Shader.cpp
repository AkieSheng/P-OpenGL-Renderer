#include "renderer/Shader.h"

#include <fstream>
#include <sstream>
#include <iostream>

#include <glad/glad.h>
#include <glm/gtc/type_ptr.hpp>

Shader::Shader(const std::string& vertexPath, const std::string& fragmentPath)
{
    LoadFromFiles(vertexPath, fragmentPath);
}

Shader::~Shader()
{
    if (m_Program)
        glDeleteProgram(m_Program);
}

Shader::Shader(Shader&& other) noexcept
{
    m_Program = other.m_Program;
    other.m_Program = 0;
}

Shader& Shader::operator=(Shader&& other) noexcept
{
    if (this != &other)
    {
        if (m_Program) glDeleteProgram(m_Program);
        m_Program = other.m_Program;
        other.m_Program = 0;
    }
    return *this;
}

bool Shader::LoadFromFiles(const std::string& vertexPath, const std::string& fragmentPath)
{
    const std::string vs = ReadTextFile(vertexPath);
    const std::string fs = ReadTextFile(fragmentPath);
    if (vs.empty() || fs.empty())
        return false;

    const unsigned int vsID = CompileStage(GL_VERTEX_SHADER, vs);
    const unsigned int fsID = CompileStage(GL_FRAGMENT_SHADER, fs);
    if (!vsID || !fsID)
        return false;

    unsigned int program = glCreateProgram();
    glAttachShader(program, vsID);
    glAttachShader(program, fsID);
    glLinkProgram(program);

    glDeleteShader(vsID);
    glDeleteShader(fsID);

    if (!CheckProgramLink(program))
    {
        glDeleteProgram(program);
        return false;
    }

    if (m_Program) glDeleteProgram(m_Program);
    m_Program = program;
    return true;
}

void Shader::Bind() const
{
    glUseProgram(m_Program);
}

void Shader::Unbind()
{
    glUseProgram(0);
}

void Shader::SetInt(const char* name, int v) const
{
    if (m_Program == 0) return;
    glUniform1i(glGetUniformLocation(m_Program, name), v);
}

void Shader::SetFloat(const char* name, float v) const
{
    if (m_Program == 0) return;
    glUniform1f(glGetUniformLocation(m_Program, name), v);
}

void Shader::SetVec3(const char* name, const glm::vec3& v) const
{
    if (m_Program == 0) return;
    glUniform3f(glGetUniformLocation(m_Program, name), v.x, v.y, v.z);
}

void Shader::SetMat4(const char* name, const glm::mat4& m) const
{
    if (m_Program == 0) return;
    glUniformMatrix4fv(glGetUniformLocation(m_Program, name), 1, GL_FALSE, glm::value_ptr(m));
}

std::string Shader::ReadTextFile(const std::string& path)
{
    std::ifstream file(path, std::ios::in);
    if (!file)
    {
        std::cerr << "[Shader] Failed to open file: " << path << "\n";
        return {};
    }

    std::stringstream ss;
    ss << file.rdbuf();
    return ss.str();
}

unsigned int Shader::CompileStage(unsigned int type, const std::string& source)
{
    unsigned int id = glCreateShader(type);
    const char* src = source.c_str();
    glShaderSource(id, 1, &src, nullptr);
    glCompileShader(id);

    int ok = 0;
    glGetShaderiv(id, GL_COMPILE_STATUS, &ok);
    if (!ok)
    {
        int len = 0;
        glGetShaderiv(id, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetShaderInfoLog(id, len, &len, log.data());

        std::cerr << "[Shader] Compile failed: "
            << (type == GL_VERTEX_SHADER ? "VERTEX" : "FRAGMENT")
            << "\n" << log << "\n";

        glDeleteShader(id);
        return 0;
    }
    return id;
}

bool Shader::CheckProgramLink(unsigned int program)
{
    int ok = 0;
    glGetProgramiv(program, GL_LINK_STATUS, &ok);
    if (!ok)
    {
        int len = 0;
        glGetProgramiv(program, GL_INFO_LOG_LENGTH, &len);
        std::string log(len, '\0');
        glGetProgramInfoLog(program, len, &len, log.data());
        std::cerr << "[Shader] Link failed:\n" << log << "\n";
        return false;
    }
    return true;
}