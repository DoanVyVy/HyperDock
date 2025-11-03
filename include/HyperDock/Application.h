#pragma once

#include "Common.h"
#include "Window.h"
#include "Renderer.h"
#include "DockManager.h"

namespace HyperDock {

    class Application {
    public:
        Application();
        ~Application();

        bool Initialize();
        void Run();
        void Shutdown();

        static Application* GetInstance() { return s_instance; }

    private:
        void Update();
        void Render();
        void CalculateDeltaTime();
        void InitializeDefaultApps();

        static Application* s_instance;

        std::unique_ptr<Window> m_window;
        std::unique_ptr<Renderer> m_renderer;
        std::unique_ptr<DockManager> m_dockManager;

        bool m_isRunning;
        TimePoint m_lastFrameTime;
        float m_deltaTime;

        // Performance monitoring
        float m_fpsTimer;
        int m_frameCount;
        float m_fps;
    };

} // namespace HyperDock
