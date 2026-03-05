#pragma once
#include <memory>

#include "scene/Camera.h"
#include "renderer/Shader.h"
#include "renderer/Texture.h"
#include "renderer/VertexArray.h"
#include "renderer/VertexBuffer.h"
#include "renderer/IndexBuffer.h"

class ShadowDemo
{
public:
    void Init();
    void Update(float dt, const Camera& camera);
    void Render(const Camera& camera);

    // 后面想做个开关，给 Application 的按键回调用
    void TogglePCF() { m_UsePCF = !m_UsePCF; }
    void BiasUp() { m_ShadowBias *= 1.25f; }
    void BiasDown() { m_ShadowBias *= 0.8f; }

private:
    struct Mesh
    {
        VertexArray vao;
        std::unique_ptr<VertexBuffer> vbo;
        std::unique_ptr<IndexBuffer> ibo;
        void Draw() const;
    };

    void BuildMeshes();
    void CreateShadowMapResources();
    void RenderSceneDepthPass(const glm::mat4& lightVP);
    void RenderSceneLightingPass(const Camera& camera, const glm::mat4& lightVP);

private:
    // Shaders
    Shader m_DepthShader;      // shadow_depth.*
    Shader m_ShadowPhongShader;// shadow_phong.*

    // 原 phong shader
    // Shader m_PhongShader;

    Texture2D m_Diffuse;

    Mesh m_Plane;
    Mesh m_Cube;

    // Shadow map resources
    unsigned int m_ShadowFBO = 0;
    unsigned int m_ShadowDepthTex = 0;
    int m_ShadowSize = 2048; // 1024/2048 都行

    // Light setup
    glm::vec3 m_LightPos = { 2.5f, 4.0f, 2.0f };

    // Controls
    bool m_UsePCF = true;
    float m_ShadowBias = 0.0035f;

    float m_Time = 0.0f;
};