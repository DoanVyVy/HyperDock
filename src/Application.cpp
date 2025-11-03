#include "HyperDock/Application.h"
#include <stdexcept>

namespace HyperDock {

    Application* Application::s_instance = nullptr;

    Application::Application()
        : m_window(nullptr)
        , m_renderer(nullptr)
        , m_dockManager(nullptr)
        , m_isRunning(false)
        , m_deltaTime(0.0f)
        , m_fpsTimer(0.0f)
        , m_frameCount(0)
        , m_fps(0.0f)
    {
        if (s_instance) {
            throw std::runtime_error("Application instance already exists");
        }
        s_instance = this;
    }

    Application::~Application() {
        Shutdown();
        s_instance = nullptr;
    }

    bool Application::Initialize() {
        // Create window
        m_window = std::make_unique<Window>();
        if (!m_window->Initialize(800, DOCK_DEFAULT_HEIGHT)) {
            return false;
        }

        // Create renderer
        m_renderer = std::make_unique<Renderer>();
        if (!m_renderer->Initialize(m_window->GetHandle(), m_window->GetWidth(), m_window->GetHeight())) {
            return false;
        }

        // Setup ImGui
        IMGUI_CHECKVERSION();
        ImGui::CreateContext();
        ImGuiIO& io = ImGui::GetIO();
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableKeyboard;
        io.ConfigFlags |= ImGuiConfigFlags_NavEnableGamepad;

        // Setup ImGui style
        ImGui::StyleColorsDark();

        // Customize style for dock
        ImGuiStyle& style = ImGui::GetStyle();
        style.WindowRounding = 10.0f;
        style.FrameRounding = 5.0f;
        style.Alpha = 0.95f;

        // Setup Platform/Renderer backends
        ImGui_ImplWin32_Init(m_window->GetHandle());
        ImGui_ImplDX11_Init(m_renderer->GetDevice(), m_renderer->GetContext());

        // Create dock manager
        m_dockManager = std::make_unique<DockManager>();
        if (!m_dockManager->Initialize(m_renderer.get())) {
            return false;
        }

        // Initialize default apps
        InitializeDefaultApps();

        m_window->Show();
        m_lastFrameTime = std::chrono::steady_clock::now();

        return true;
    }

    void Application::Run() {
        m_isRunning = true;

        while (m_isRunning) {
            // Process messages
            if (!m_window->ProcessMessages()) {
                m_isRunning = false;
                break;
            }

            // Calculate delta time
            CalculateDeltaTime();

            // Update
            Update();

            // Render
            Render();
        }
    }

    void Application::Shutdown() {
        if (m_dockManager) {
            m_dockManager->Shutdown();
            m_dockManager.reset();
        }

        // Cleanup ImGui
        ImGui_ImplDX11_Shutdown();
        ImGui_ImplWin32_Shutdown();
        ImGui::DestroyContext();

        if (m_renderer) {
            m_renderer->Shutdown();
            m_renderer.reset();
        }

        if (m_window) {
            m_window->Shutdown();
            m_window.reset();
        }
    }

    void Application::Update() {
        // Start ImGui frame
        ImGui_ImplDX11_NewFrame();
        ImGui_ImplWin32_NewFrame();
        ImGui::NewFrame();

        // Update dock manager
        if (m_dockManager) {
            m_dockManager->Update(m_deltaTime);
        }

        // Handle input
        ImGuiIO& io = ImGui::GetIO();
        if (io.MousePos.x >= 0 && io.MousePos.y >= 0) {
            m_dockManager->HandleMouseMove(
                static_cast<int>(io.MousePos.x),
                static_cast<int>(io.MousePos.y)
            );

            if (ImGui::IsMouseClicked(ImGuiMouseButton_Left)) {
                m_dockManager->HandleClick(
                    static_cast<int>(io.MousePos.x),
                    static_cast<int>(io.MousePos.y)
                );
            }
        }

        // FPS counter
        m_fpsTimer += m_deltaTime;
        m_frameCount++;
        if (m_fpsTimer >= 1.0f) {
            m_fps = m_frameCount / m_fpsTimer;
            m_frameCount = 0;
            m_fpsTimer = 0.0f;

            // Output FPS to debug console
            char buffer[64];
            sprintf_s(buffer, "FPS: %.1f\n", m_fps);
            OutputDebugStringA(buffer);
        }
    }

    void Application::Render() {
        // Begin rendering
        m_renderer->BeginFrame();

        // Render dock
        if (m_dockManager) {
            m_dockManager->Render();
        }

        // Render ImGui
        ImGui::Render();
        ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());

        // End rendering
        m_renderer->EndFrame();
    }

    void Application::CalculateDeltaTime() {
        TimePoint currentTime = std::chrono::steady_clock::now();
        Duration duration = currentTime - m_lastFrameTime;
        m_deltaTime = duration.count();
        m_lastFrameTime = currentTime;
    }

    void Application::InitializeDefaultApps() {
        // Add some default pinned applications (Windows defaults)
        m_dockManager->AddPinnedApp(L"Edge", L"C:\\Program Files (x86)\\Microsoft\\Edge\\Application\\msedge.exe");
        m_dockManager->AddPinnedApp(L"Explorer", L"C:\\Windows\\explorer.exe");
        m_dockManager->AddPinnedApp(L"Notepad", L"C:\\Windows\\System32\\notepad.exe");
        m_dockManager->AddPinnedApp(L"Calculator", L"C:\\Windows\\System32\\calc.exe");
    }

} // namespace HyperDock
