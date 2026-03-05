#pragma once
#include <functional>
#include <string>

struct GLFWwindow;

class Window
{
public:
    using KeyCallback = std::function<void(int key, int scancode, int action, int mods)>;
    using MouseMoveCallback = std::function<void(double dx, double dy)>;
    using ScrollCallback = std::function<void(double xoff, double yoff)>;

    Window(int width, int height, const std::string& title);
    ~Window();

    Window(const Window&) = delete;
    Window& operator=(const Window&) = delete;

    bool ShouldClose() const;
    void PollEvents() const;
    void SwapBuffers() const;

    int Width() const { return m_Width; }
    int Height() const { return m_Height; }

    GLFWwindow* Handle() const { return m_Window; }

    bool IsKeyDown(int glfwKey) const;

    void SetKeyCallback(KeyCallback cb);
    void SetMouseMoveCallback(MouseMoveCallback cb);
    void SetScrollCallback(ScrollCallback cb);
    void SetCursorCaptured(bool captured);
    void SetTitle(const std::string& title);

private:
    static void GLFWErrorCallback(int error, const char* description);
    static void GLFWKeyCallback(GLFWwindow* window, int key, int scancode, int action, int mods);
    static void GLFWCursorPosCallback(GLFWwindow* window, double xpos, double ypos);
    static void GLFWScrollCallback(GLFWwindow* window, double xoff, double yoff);

private:
    GLFWwindow* m_Window = nullptr;
    int m_Width = 0;
    int m_Height = 0;

    KeyCallback m_KeyCallback;
    MouseMoveCallback m_MouseMoveCallback;
    ScrollCallback m_ScrollCallback;

    bool m_FirstMouse = true;
    double m_LastX = 0.0;
    double m_LastY = 0.0;
};