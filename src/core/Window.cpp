#include "core/Window.h"

#include <iostream>
#include <stdexcept>

#include <glad/glad.h>     // 必须先 glad
#include <GLFW/glfw3.h>

#include "core/Debug.h"

Window::Window(int width, int height, const std::string& title)
    : m_Width(width), m_Height(height)
{
    glfwSetErrorCallback(GLFWErrorCallback);

    if (!glfwInit())
        throw std::runtime_error("glfwInit failed");

    // OpenGL 3.3 Core
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);

#if defined(_DEBUG)
    glfwWindowHint(GLFW_OPENGL_DEBUG_CONTEXT, GLFW_TRUE);
#endif

    m_Window = glfwCreateWindow(width, height, title.c_str(), nullptr, nullptr);
    if (!m_Window)
    {
        glfwTerminate();
        throw std::runtime_error("glfwCreateWindow failed");
    }

    glfwMakeContextCurrent(m_Window);

    // 测试下来关掉垂直同步的话 FPS 会很高，所以这里打开
    // glfwSwapInterval(0);
    glfwSwapInterval(1);

    // GLAD 初始化
    if (!gladLoadGLLoader((GLADloadproc)glfwGetProcAddress))
        throw std::runtime_error("gladLoadGLLoader failed");

    // 打印 OpenGL 信息
    std::cout << "[OpenGL] Vendor:   " << glGetString(GL_VENDOR) << "\n";
    std::cout << "[OpenGL] Renderer: " << glGetString(GL_RENDERER) << "\n";
    std::cout << "[OpenGL] Version:  " << glGetString(GL_VERSION) << "\n";

#if defined(_DEBUG)
    Debug::InitGLDebugOutput();
#endif

    // 绑定 this 供静态回调
    glfwSetWindowUserPointer(m_Window, this);

    glfwSetKeyCallback(m_Window, GLFWKeyCallback);
    glfwSetCursorPosCallback(m_Window, GLFWCursorPosCallback);
    glfwSetScrollCallback(m_Window, GLFWScrollCallback);

    // 捕获鼠标（FPS 相机）
    glfwSetInputMode(m_Window, GLFW_CURSOR, GLFW_CURSOR_DISABLED);

    glViewport(0, 0, width, height);
}

Window::~Window()
{
    if (m_Window)
    {
        glfwDestroyWindow(m_Window);
        m_Window = nullptr;
    }
    glfwTerminate();
}

bool Window::ShouldClose() const
{
    return glfwWindowShouldClose(m_Window) != 0;
}

void Window::PollEvents() const
{
    glfwPollEvents();
}

void Window::SwapBuffers() const
{
    glfwSwapBuffers(m_Window);
}

bool Window::IsKeyDown(int glfwKey) const
{
    return glfwGetKey(m_Window, glfwKey) == GLFW_PRESS;
}

void Window::SetKeyCallback(KeyCallback cb)
{
    m_KeyCallback = std::move(cb);
}

void Window::SetMouseMoveCallback(MouseMoveCallback cb)
{
    m_MouseMoveCallback = std::move(cb);
}

void Window::SetScrollCallback(ScrollCallback cb)
{
    m_ScrollCallback = std::move(cb);
}

void Window::SetCursorCaptured(bool captured)
{
    glfwSetInputMode(m_Window, GLFW_CURSOR, captured ? GLFW_CURSOR_DISABLED : GLFW_CURSOR_NORMAL);
    m_FirstMouse = true; // 重新捕获保持镜头稳定
}

void Window::SetTitle(const std::string& title)
{
    glfwSetWindowTitle(m_Window, title.c_str());
}

void Window::GLFWErrorCallback(int error, const char* description)
{
    std::cerr << "[GLFW Error] (" << error << ") " << description << "\n";
}

void Window::GLFWKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods)
{
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (self && self->m_KeyCallback)
        self->m_KeyCallback(key, scancode, action, mods);
}

void Window::GLFWCursorPosCallback(GLFWwindow* window, double xpos, double ypos)
{
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (!self) return;

    if (self->m_FirstMouse)
    {
        self->m_FirstMouse = false;
        self->m_LastX = xpos;
        self->m_LastY = ypos;
    }

    const double dx = xpos - self->m_LastX;
    const double dy = self->m_LastY - ypos; // 这里 y 反了过来
    self->m_LastX = xpos;
    self->m_LastY = ypos;

    if (self->m_MouseMoveCallback)
        self->m_MouseMoveCallback(dx, dy);
}

void Window::GLFWScrollCallback(GLFWwindow* window, double xoff, double yoff)
{
    auto* self = static_cast<Window*>(glfwGetWindowUserPointer(window));
    if (self && self->m_ScrollCallback)
        self->m_ScrollCallback(xoff, yoff);
}