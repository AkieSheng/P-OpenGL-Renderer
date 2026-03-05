#pragma once
#include <glm/glm.hpp>
#include "core/Window.h"

class Camera
{
public:
    Camera(float fovDegrees, float aspect, float zNear, float zFar);

    void SetAspect(float aspect);

    void OnKeyboard(const Window& window, float dt);
    void OnMouseMove(double dx, double dy);
    void OnMouseScroll(double yoff);

    glm::mat4 View() const;
    glm::mat4 Proj() const;

    glm::vec3 Position() const { return m_Pos; }
    float FovDegrees() const { return m_Fov; }

private:
    void UpdateVectors();

private:
    glm::vec3 m_Pos{ 0.0f, 1.0f, 3.0f };
    glm::vec3 m_Front{ 0.0f, 0.0f, -1.0f };
    glm::vec3 m_Up{ 0.0f, 1.0f, 0.0f };
    glm::vec3 m_Right{ 1.0f, 0.0f, 0.0f };
    glm::vec3 m_WorldUp{ 0.0f, 1.0f, 0.0f };

    float m_Yaw = -90.0f;   // 看向 -Z
    float m_Pitch = 0.0f;

    float m_Fov = 60.0f;
    float m_Aspect = 16.0f / 9.0f;
    float m_ZNear = 0.1f;
    float m_ZFar = 200.0f;

    float m_MoveSpeed = 4.5f;
    float m_MouseSensitivity = 0.10f;
};