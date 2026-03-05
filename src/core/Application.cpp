#include "core/Application.h"
#include "core/Window.h"
#include "demos/InstancingDemo.h"

#include <iostream>
#include <algorithm>

#include <glad/glad.h>
#include <GLFW/glfw3.h>

Application::Application()
    : m_Camera(60.0f, 1280.0f / 720.0f, 0.1f, 200.0f)
{
    m_Window = std::make_unique<Window>(1280, 720, "OpenGLRenderer");

    // 绑定回调，用 lambda 把 this 塞进去
    m_Window->SetKeyCallback([this](int key, int scancode, int action, int mods) {
        this->OnKey(key, scancode, action, mods);
        });

    // 鼠标控制相机
    m_Window->SetMouseMoveCallback([this](double x, double y) {
        m_Camera.OnMouseMove(x, y);
        });

    m_Window->SetScrollCallback([this](double /*xoff*/, double yoff) {
        m_Camera.OnMouseScroll(yoff);
        });

    // OpenGL 全局状态
    glEnable(GL_DEPTH_TEST);
    glDepthFunc(GL_LESS);

    glEnable(GL_CULL_FACE);
    glCullFace(GL_BACK);
    glFrontFace(GL_CCW);

    // 资源加载/创建
    m_ShadowDemo = std::make_unique<ShadowDemo>();
    m_InstancingDemo = std::make_unique<InstancingDemo>();
    m_ShadowDemo->Init();
    m_InstancingDemo->Init();
}

Application::~Application() = default;

void Application::Run()
{
    double lastTime = glfwGetTime();
    double fpsTimer = 0.0;
    int frameCount = 0;

    while (m_Running && !m_Window->ShouldClose())
    {
        const double now = glfwGetTime();
        const float dt = static_cast<float>(now - lastTime);
        lastTime = now;

        fpsTimer += dt;
        frameCount++;
        if (fpsTimer >= 1.0)
        {
            const double fps = frameCount / fpsTimer;
            frameCount = 0;
            fpsTimer = 0.0;
            if (m_ActiveDemo == DemoType::Shadow)
            {
                m_Window->SetTitle("OpenGLRenderer | Shadow Demo | FPS: " + std::to_string((int)fps));
            }
            else
            {
                const int n = m_InstancingDemo->InstanceCount();
                m_Window->SetTitle("OpenGLRenderer | Instancing " + std::to_string(n) + " cubes | FPS: " + std::to_string((int)fps));
            }
        }

        m_Window->PollEvents();

        // 相机输入
        m_Camera.OnKeyboard(*m_Window, dt);

        OnUpdate(dt);
        OnRender();

        m_Window->SwapBuffers();
    }
}

void Application::OnUpdate(float dt)
{
    (void)dt;
    switch (m_ActiveDemo)
    {
    case DemoType::Shadow:
        m_ShadowDemo->Update(dt, m_Camera);
        break;
    case DemoType::Instancing:
        m_InstancingDemo->Update(dt, m_Camera);
        break;
    }
}

void Application::OnRender()
{
    // 清屏（后面考虑按 demo 不同设置不同背景色）
    glClearColor(0.07f, 0.07f, 0.09f, 1.0f);
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    switch (m_ActiveDemo)
    {
    case DemoType::Shadow:
        m_ShadowDemo->Render(m_Camera);
        break;
    case DemoType::Instancing:
        m_InstancingDemo->Render(m_Camera);
        break;
    }
}

void Application::OnKey(int key, int scancode, int action, int mods)
{
    (void)scancode; (void)mods;

    if (action == GLFW_PRESS)
    {
        if (key == GLFW_KEY_ESCAPE)
        {
            m_Running = false;
        }
        else if (key == GLFW_KEY_1)
        {
            m_ActiveDemo = DemoType::Shadow;
            std::cout << "[App] Switch Demo: Shadow\n";
        }
        else if (key == GLFW_KEY_2)
        {
            m_ActiveDemo = DemoType::Instancing;
            std::cout << "[App] Switch Demo: Instancing\n";
        }
    }

    static bool captured = true;
    if (action == GLFW_PRESS && key == GLFW_KEY_F1) {
        captured = !captured;
        m_Window->SetCursorCaptured(captured);
    }
}