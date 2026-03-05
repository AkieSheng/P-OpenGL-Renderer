#include "scene/Camera.h"

#include <glm/gtc/matrix_transform.hpp>
#include <algorithm>

#include <GLFW/glfw3.h>

Camera::Camera(float fovDegrees, float aspect, float zNear, float zFar)
    : m_Fov(fovDegrees), m_Aspect(aspect), m_ZNear(zNear), m_ZFar(zFar)
{
    UpdateVectors();
}

void Camera::SetAspect(float aspect)
{
    m_Aspect = aspect;
}

void Camera::OnKeyboard(const Window& window, float dt)
{
    const float v = m_MoveSpeed * dt;

    if (window.IsKeyDown(GLFW_KEY_W)) m_Pos += m_Front * v;
    if (window.IsKeyDown(GLFW_KEY_S)) m_Pos -= m_Front * v;
    if (window.IsKeyDown(GLFW_KEY_A)) m_Pos -= m_Right * v;
    if (window.IsKeyDown(GLFW_KEY_D)) m_Pos += m_Right * v;

    if (window.IsKeyDown(GLFW_KEY_Q)) m_Pos -= m_WorldUp * v;
    if (window.IsKeyDown(GLFW_KEY_E)) m_Pos += m_WorldUp * v;
}

void Camera::OnMouseMove(double dx, double dy)
{
    m_Yaw += static_cast<float>(dx) * m_MouseSensitivity;
    m_Pitch += static_cast<float>(dy) * m_MouseSensitivity;

    m_Pitch = std::clamp(m_Pitch, -89.0f, 89.0f);

    UpdateVectors();
}

void Camera::OnMouseScroll(double yoff)
{
    m_Fov -= static_cast<float>(yoff);
    m_Fov = std::clamp(m_Fov, 30.0f, 90.0f);
}

glm::mat4 Camera::View() const
{
    return glm::lookAt(m_Pos, m_Pos + m_Front, m_Up);
}

glm::mat4 Camera::Proj() const
{
    return glm::perspective(glm::radians(m_Fov), m_Aspect, m_ZNear, m_ZFar);
}

void Camera::UpdateVectors()
{
    glm::vec3 front;
    front.x = cos(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    front.y = sin(glm::radians(m_Pitch));
    front.z = sin(glm::radians(m_Yaw)) * cos(glm::radians(m_Pitch));
    m_Front = glm::normalize(front);

    m_Right = glm::normalize(glm::cross(m_Front, m_WorldUp));
    m_Up = glm::normalize(glm::cross(m_Right, m_Front));
}