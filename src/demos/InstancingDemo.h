#pragma once
#include <vector>
#include "scene/Camera.h"

#include "renderer/Shader.h"
#include "renderer/VertexArray.h"
#include "renderer/VertexBuffer.h"
#include "renderer/IndexBuffer.h"

class InstancingDemo
{
public:
    void Init();
    void Update(float dt, const Camera& camera);
    void Render(const Camera& camera);
    int InstanceCount() const { return m_InstanceCount; }

private:
    void BuildMeshAndInstances();

private:
    Shader m_Shader;

    VertexArray m_VAO;
    VertexBuffer* m_VBO = nullptr;
    IndexBuffer* m_IBO = nullptr;

    VertexBuffer* m_InstanceVBO = nullptr;
    int m_InstanceCount = 0;

    float m_Time = 0.0f;
};