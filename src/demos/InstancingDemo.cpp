#include "demos/InstancingDemo.h"

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <vector>
#include <iostream>

struct VertexPNUT
{
    glm::vec3 pos;
    glm::vec3 nrm;
    glm::vec2 uv;
};

void InstancingDemo::Init()
{
    m_Shader.LoadFromFiles("assets/shaders/instancing.vert", "assets/shaders/instancing.frag");
    BuildMeshAndInstances();
}

void InstancingDemo::BuildMeshAndInstances()
{
    // Cube mesh (24 verts / 36 indices)
    const float h = 0.5f;

    VertexPNUT verts[24] = {
        // +Z
        {{-h,-h, h},{0,0,1},{0,0}}, {{ h,-h, h},{0,0,1},{1,0}}, {{ h, h, h},{0,0,1},{1,1}}, {{-h, h, h},{0,0,1},{0,1}},
        // -Z
        {{ h,-h,-h},{0,0,-1},{0,0}}, {{-h,-h,-h},{0,0,-1},{1,0}}, {{-h, h,-h},{0,0,-1},{1,1}}, {{ h, h,-h},{0,0,-1},{0,1}},
        // -X
        {{-h,-h,-h},{-1,0,0},{0,0}}, {{-h,-h, h},{-1,0,0},{1,0}}, {{-h, h, h},{-1,0,0},{1,1}}, {{-h, h,-h},{-1,0,0},{0,1}},
        // +X
        {{ h,-h, h},{1,0,0},{0,0}}, {{ h,-h,-h},{1,0,0},{1,0}}, {{ h, h,-h},{1,0,0},{1,1}}, {{ h, h, h},{1,0,0},{0,1}},
        // +Y
        {{-h, h, h},{0,1,0},{0,0}}, {{ h, h, h},{0,1,0},{1,0}}, {{ h, h,-h},{0,1,0},{1,1}}, {{-h, h,-h},{0,1,0},{0,1}},
        // -Y
        {{-h,-h,-h},{0,-1,0},{0,0}}, {{ h,-h,-h},{0,-1,0},{1,0}}, {{ h,-h, h},{0,-1,0},{1,1}}, {{-h,-h, h},{0,-1,0},{0,1}},
    };

    uint32_t indices[36] = {
        0,1,2, 0,2,3,
        4,5,6, 4,6,7,
        8,9,10, 8,10,11,
        12,13,14, 12,14,15,
        16,17,18, 16,18,19,
        20,21,22, 20,22,23
    };

    // Build instance transforms
    // 测试 100x100
    const int N = 100;
    m_InstanceCount = N * N;

    std::vector<glm::mat4> models;
    models.reserve(m_InstanceCount);

    const float spacing = 1.2f;
    for (int x = 0; x < N; ++x)
    {
        for (int z = 0; z < N; ++z)
        {
            glm::mat4 m(1.0f);
            m = glm::translate(m, glm::vec3(
                (x - N / 2) * spacing,
                0.5f,
                (z - N / 2) * spacing
            ));
            models.push_back(m);
        }
    }

    // Upload buffers
    m_VAO.Bind();

    m_VBO = new VertexBuffer(verts, sizeof(verts), GL_STATIC_DRAW);
    m_IBO = new IndexBuffer(indices, 36, GL_STATIC_DRAW);

    VertexArray::EnableAttrib(0, 3, GL_FLOAT, false, sizeof(VertexPNUT), (const void*)offsetof(VertexPNUT, pos));
    VertexArray::EnableAttrib(1, 3, GL_FLOAT, false, sizeof(VertexPNUT), (const void*)offsetof(VertexPNUT, nrm));
    VertexArray::EnableAttrib(2, 2, GL_FLOAT, false, sizeof(VertexPNUT), (const void*)offsetof(VertexPNUT, uv));

    // Instance buffer (mat4 occupies locations 3,4,5,6)
    m_InstanceVBO = new VertexBuffer(models.data(), (uint32_t)(models.size() * sizeof(glm::mat4)), GL_STATIC_DRAW);

    const int stride = sizeof(glm::mat4);
    for (int i = 0; i < 4; ++i)
    {
        const unsigned int loc = 3 + i;
        glEnableVertexAttribArray(loc);
        glVertexAttribPointer(loc, 4, GL_FLOAT, GL_FALSE, stride, (void*)(sizeof(glm::vec4) * i));
        glVertexAttribDivisor(loc, 1);
    }

    VertexArray::Unbind();
}

void InstancingDemo::Update(float dt, const Camera& /*camera*/)
{
    m_Time += dt;
}

void InstancingDemo::Render(const Camera& camera)
{
    if (m_Shader.ID() == 0) return;

    m_Shader.Bind();
    m_Shader.SetMat4("uView", camera.View());
    m_Shader.SetMat4("uProj", camera.Proj());

    m_Shader.SetVec3("uLightPos", glm::vec3(10.0f, 15.0f, 10.0f));
    m_Shader.SetVec3("uLightColor", glm::vec3(1.0f));
    m_Shader.SetVec3("uCameraPos", camera.Position());

    // 纹理
    m_Shader.SetInt("uUseTexture", 1);

    m_VAO.Bind();
    m_IBO->Bind();
    glDrawElementsInstanced(GL_TRIANGLES, (GLsizei)m_IBO->Count(), GL_UNSIGNED_INT, nullptr, m_InstanceCount);
    VertexArray::Unbind();
}