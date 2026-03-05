#include "demos/ShadowDemo.h"

#include <glad/glad.h>
#include <glm/glm.hpp>
#include <glm/gtc/matrix_transform.hpp>

#include <iostream>

struct VertexPNUT
{
    glm::vec3 pos;
    glm::vec3 nrm;
    glm::vec2 uv;
};

void ShadowDemo::Mesh::Draw() const
{
    vao.Bind();
    ibo->Bind();
    glDrawElements(GL_TRIANGLES, (GLsizei)ibo->Count(), GL_UNSIGNED_INT, nullptr);
    VertexArray::Unbind();
}

void ShadowDemo::Init()
{
    // 1) Load shaders
    if (!m_DepthShader.LoadFromFiles("assets/shaders/shadow_depth.vert", "assets/shaders/shadow_depth.frag"))
    {
        std::cerr << "[ShadowDemo] Depth shader load failed.\n";
        return;
    }

    if (!m_ShadowPhongShader.LoadFromFiles("assets/shaders/shadow_phong.vert", "assets/shaders/shadow_phong.frag"))
    {
        std::cerr << "[ShadowDemo] Shadow phong shader load failed.\n";
        return;
    }

    // 2) Optional diffuse
    m_Diffuse.LoadFromFile("assets/textures/checker.png", true);

    // 3) Scene meshes
    BuildMeshes();

    // 4) Shadow resources
    CreateShadowMapResources();

    std::cout << "[ShadowDemo] Shadow mapping initialized.\n";
}

void ShadowDemo::CreateShadowMapResources()
{
    // Create depth texture
    glGenTextures(1, &m_ShadowDepthTex);
    glBindTexture(GL_TEXTURE_2D, m_ShadowDepthTex);
    glTexImage2D(GL_TEXTURE_2D, 0, GL_DEPTH_COMPONENT24, m_ShadowSize, m_ShadowSize, 0,
        GL_DEPTH_COMPONENT, GL_FLOAT, nullptr);

    // Sampling params: IMPORTANT for shadow map
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MIN_FILTER, GL_NEAREST); // 或 LINEAR
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_MAG_FILTER, GL_NEAREST);

    // Clamp to border helps avoid shadow outside range
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_S, GL_CLAMP_TO_BORDER);
    glTexParameteri(GL_TEXTURE_2D, GL_TEXTURE_WRAP_T, GL_CLAMP_TO_BORDER);
    float borderColor[4] = { 1,1,1,1 };
    glTexParameterfv(GL_TEXTURE_2D, GL_TEXTURE_BORDER_COLOR, borderColor);

    glBindTexture(GL_TEXTURE_2D, 0);

    // Create FBO
    glGenFramebuffers(1, &m_ShadowFBO);
    glBindFramebuffer(GL_FRAMEBUFFER, m_ShadowFBO);
    glFramebufferTexture2D(GL_FRAMEBUFFER, GL_DEPTH_ATTACHMENT, GL_TEXTURE_2D, m_ShadowDepthTex, 0);

    // No color output
    glDrawBuffer(GL_NONE);
    glReadBuffer(GL_NONE);

    const GLenum status = glCheckFramebufferStatus(GL_FRAMEBUFFER);
    if (status != GL_FRAMEBUFFER_COMPLETE)
    {
        std::cerr << "[ShadowDemo] Shadow FBO incomplete, status=" << status << "\n";
    }
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void ShadowDemo::BuildMeshes()
{
    // ===== Plane =====
    {
        const float s = 10.0f;
        VertexPNUT verts[4] = {
            { {-s, 0.0f, -s}, {0,1,0}, {0,0} },
            { { s, 0.0f, -s}, {0,1,0}, {1,0} },
            { { s, 0.0f,  s}, {0,1,0}, {1,1} },
            { {-s, 0.0f,  s}, {0,1,0}, {0,1} },
        };

        // 注意：如果你开启了背面剔除且地面看不见，把 indices 换成另一套绕序
        uint32_t idx[6] = { 0,2,1, 0,3,2 }; // 这套通常更稳（面朝 +Y）

        m_Plane.vao.Bind();
        m_Plane.vbo = std::make_unique<VertexBuffer>(verts, sizeof(verts), GL_STATIC_DRAW);
        m_Plane.ibo = std::make_unique<IndexBuffer>(idx, 6, GL_STATIC_DRAW);

        VertexArray::EnableAttrib(0, 3, GL_FLOAT, false, sizeof(VertexPNUT), (const void*)offsetof(VertexPNUT, pos));
        VertexArray::EnableAttrib(1, 3, GL_FLOAT, false, sizeof(VertexPNUT), (const void*)offsetof(VertexPNUT, nrm));
        VertexArray::EnableAttrib(2, 2, GL_FLOAT, false, sizeof(VertexPNUT), (const void*)offsetof(VertexPNUT, uv));
        VertexArray::Unbind();
    }

    // ===== Cube =====
    {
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

        uint32_t idx[36] = {
            0,1,2, 0,2,3,
            4,5,6, 4,6,7,
            8,9,10, 8,10,11,
            12,13,14, 12,14,15,
            16,17,18, 16,18,19,
            20,21,22, 20,22,23
        };

        m_Cube.vao.Bind();
        m_Cube.vbo = std::make_unique<VertexBuffer>(verts, sizeof(verts), GL_STATIC_DRAW);
        m_Cube.ibo = std::make_unique<IndexBuffer>(idx, 36, GL_STATIC_DRAW);

        VertexArray::EnableAttrib(0, 3, GL_FLOAT, false, sizeof(VertexPNUT), (const void*)offsetof(VertexPNUT, pos));
        VertexArray::EnableAttrib(1, 3, GL_FLOAT, false, sizeof(VertexPNUT), (const void*)offsetof(VertexPNUT, nrm));
        VertexArray::EnableAttrib(2, 2, GL_FLOAT, false, sizeof(VertexPNUT), (const void*)offsetof(VertexPNUT, uv));
        VertexArray::Unbind();
    }
}

void ShadowDemo::Update(float dt, const Camera& /*camera*/)
{
    m_Time += dt;

    // 可选：让光源绕圈动，方便验证阴影是动态的
    // float r = 3.5f;
    // m_LightPos.x = cos(m_Time * 0.6f) * r;
    // m_LightPos.z = sin(m_Time * 0.6f) * r;
}

void ShadowDemo::Render(const Camera& camera)
{
    // 计算 light VP：用 orthographic（平行光/定向光最常用）
    // 为了简单：让光朝向原点
    const glm::mat4 lightView = glm::lookAt(m_LightPos, glm::vec3(0.0f, 0.0f, 0.0f), glm::vec3(0, 1, 0));
    const float orthoSize = 12.0f;
    const glm::mat4 lightProj = glm::ortho(-orthoSize, orthoSize, -orthoSize, orthoSize, 0.5f, 30.0f);
    const glm::mat4 lightVP = lightProj * lightView;

    RenderSceneDepthPass(lightVP);
    RenderSceneLightingPass(camera, lightVP);
}

void ShadowDemo::RenderSceneDepthPass(const glm::mat4& lightVP)
{
    glViewport(0, 0, m_ShadowSize, m_ShadowSize);
    glBindFramebuffer(GL_FRAMEBUFFER, m_ShadowFBO);
    glClear(GL_DEPTH_BUFFER_BIT);

    // 减少 acne 的常用手段之一：depth pass cull front
    glEnable(GL_CULL_FACE);
    glCullFace(GL_FRONT);

    // 可选：polygon offset（你后面如果还有 acne 再开）
    // glEnable(GL_POLYGON_OFFSET_FILL);
    // glPolygonOffset(2.0f, 4.0f);

    m_DepthShader.Bind();
    m_DepthShader.SetMat4("uLightVP", lightVP);

    // Plane
    {
        glm::mat4 model(1.0f);
        m_DepthShader.SetMat4("uModel", model);
        m_Plane.Draw();
    }
    // Cube
    {
        glm::mat4 model(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, 0.5f, 0.0f));
        m_DepthShader.SetMat4("uModel", model);
        m_Cube.Draw();
    }

    // glDisable(GL_POLYGON_OFFSET_FILL);

    glCullFace(GL_BACK);
    glBindFramebuffer(GL_FRAMEBUFFER, 0);
}

void ShadowDemo::RenderSceneLightingPass(const Camera& camera, const glm::mat4& lightVP)
{
    // 恢复窗口 viewport，这里是1280x720，其实最好是从 OpenGL 取当前 viewport 或者从 Window 传入
    // 后面考虑改成 Window->Width/Height
    glViewport(0, 0, 1280, 720);

    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    m_ShadowPhongShader.Bind();
    m_ShadowPhongShader.SetMat4("uView", camera.View());
    m_ShadowPhongShader.SetMat4("uProj", camera.Proj());
    m_ShadowPhongShader.SetMat4("uLightVP", lightVP);

    m_ShadowPhongShader.SetVec3("uCameraPos", camera.Position());
    m_ShadowPhongShader.SetVec3("uLightPos", m_LightPos);
    m_ShadowPhongShader.SetVec3("uLightColor", glm::vec3(1.0f));

    // Shadow uniforms
    glActiveTexture(GL_TEXTURE1);
    glBindTexture(GL_TEXTURE_2D, m_ShadowDepthTex);
    m_ShadowPhongShader.SetInt("uShadowMap", 1);
    m_ShadowPhongShader.SetFloat("uShadowBias", m_ShadowBias);
    m_ShadowPhongShader.SetInt("uUsePCF", m_UsePCF ? 1 : 0);

    // Diffuse texture
    m_Diffuse.Bind(0);
    m_ShadowPhongShader.SetInt("uDiffuseTex", 0);
    m_ShadowPhongShader.SetInt("uUseTexture", 1); // 纹理开 1

    // Draw scene
    {
        glm::mat4 model(1.0f);
        m_ShadowPhongShader.SetMat4("uModel", model);
        m_Plane.Draw();
    }
    {
        glm::mat4 model(1.0f);
        model = glm::translate(model, glm::vec3(0.0f, 0.5f, 0.0f));
        m_ShadowPhongShader.SetMat4("uModel", model);
        m_Cube.Draw();
    }
}