#pragma once
#include <memory>

#include "core/Window.h"
#include "scene/Camera.h"
#include "demos/ShadowDemo.h"
#include "demos/InstancingDemo.h"

class Application
{
public:
    Application();
    ~Application();

    void Run();

private:
    void OnUpdate(float dt);
    void OnRender();
    void OnKey(int key, int scancode, int action, int mods);

private:
    std::unique_ptr<Window> m_Window;

    Camera m_Camera;

    std::unique_ptr<ShadowDemo> m_ShadowDemo;
    std::unique_ptr<InstancingDemo> m_InstancingDemo;

    enum class DemoType
    {
        Shadow = 0,
        Instancing = 1,
    };
    DemoType m_ActiveDemo = DemoType::Shadow;

    bool m_Running = true;
};