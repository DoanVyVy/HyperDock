#include "HyperDock/Window.h"
#include <stdexcept>

// Forward declare ImGui Win32 handler
extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wParam, LPARAM lParam);

namespace HyperDock {

    Window::Window()
        : m_hwnd(nullptr)
        , m_wc{}
        , m_width(0)
        , m_height(0)
        , m_isInitialized(false)
    {
    }

    Window::~Window() {
        Shutdown();
    }

    bool Window::Initialize(int width, int height) {
        if (m_isInitialized) {
            return true;
        }

        m_width = width;
        m_height = height;

        RegisterWindowClass();
        CreateWindowHandle(width, height);
        SetupTransparency();
        PositionAtBottom();

        m_isInitialized = true;
        return true;
    }

    void Window::Shutdown() {
        if (m_hwnd) {
            DestroyWindow(m_hwnd);
            m_hwnd = nullptr;
        }

        if (m_wc.lpszClassName) {
            UnregisterClassW(m_wc.lpszClassName, m_wc.hInstance);
        }

        m_isInitialized = false;
    }

    void Window::RegisterWindowClass() {
        m_wc = {};
        m_wc.cbSize = sizeof(WNDCLASSEXW);
        m_wc.style = CS_HREDRAW | CS_VREDRAW;
        m_wc.lpfnWndProc = WindowProc;
        m_wc.hInstance = GetModuleHandle(nullptr);
        m_wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
        m_wc.lpszClassName = L"HyperDockWindowClass";

        if (!RegisterClassExW(&m_wc)) {
            throw std::runtime_error("Failed to register window class");
        }
    }

    void Window::CreateWindowHandle(int width, int height) {
        DWORD dwExStyle = WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT | WS_EX_TOOLWINDOW;
        DWORD dwStyle = WS_POPUP;

        m_hwnd = CreateWindowExW(
            dwExStyle,
            m_wc.lpszClassName,
            L"HyperDock",
            dwStyle,
            0, 0, width, height,
            nullptr, nullptr,
            m_wc.hInstance,
            this
        );

        if (!m_hwnd) {
            throw std::runtime_error("Failed to create window");
        }

        // Store pointer to this window object
        SetWindowLongPtrW(m_hwnd, GWLP_USERDATA, reinterpret_cast<LONG_PTR>(this));
    }

    void Window::SetupTransparency() {
        // Enable transparency with DWM
        MARGINS margins = { -1, -1, -1, -1 };
        DwmExtendFrameIntoClientArea(m_hwnd, &margins);

        // Set layered window attributes
        SetLayeredWindowAttributes(m_hwnd, RGB(0, 0, 0), 0, LWA_COLORKEY);
    }

    void Window::PositionAtBottom() {
        // Get primary monitor work area
        RECT workArea;
        SystemParametersInfoW(SPI_GETWORKAREA, 0, &workArea, 0);

        int screenWidth = workArea.right - workArea.left;
        int screenHeight = workArea.bottom - workArea.top;

        // Center horizontally, position at bottom
        int x = workArea.left + (screenWidth - m_width) / 2;
        int y = workArea.bottom - m_height - 10; // 10px from bottom

        SetWindowPos(m_hwnd, HWND_TOPMOST, x, y, m_width, m_height,
            SWP_NOACTIVATE | SWP_SHOWWINDOW);
    }

    bool Window::ProcessMessages() {
        MSG msg;
        while (PeekMessageW(&msg, nullptr, 0, 0, PM_REMOVE)) {
            if (msg.message == WM_QUIT) {
                return false;
            }

            TranslateMessage(&msg);
            DispatchMessageW(&msg);
        }
        return true;
    }

    void Window::Show() {
        ShowWindow(m_hwnd, SW_SHOW);
        UpdateWindow(m_hwnd);
    }

    void Window::Hide() {
        ShowWindow(m_hwnd, SW_HIDE);
    }

    void Window::SetPosition(int x, int y) {
        SetWindowPos(m_hwnd, nullptr, x, y, 0, 0,
            SWP_NOSIZE | SWP_NOZORDER | SWP_NOACTIVATE);
    }

    void Window::SetSize(int width, int height) {
        m_width = width;
        m_height = height;
        SetWindowPos(m_hwnd, nullptr, 0, 0, width, height,
            SWP_NOMOVE | SWP_NOZORDER | SWP_NOACTIVATE);
    }

    void Window::SetAlwaysOnTop(bool onTop) {
        SetWindowPos(m_hwnd, onTop ? HWND_TOPMOST : HWND_NOTOPMOST,
            0, 0, 0, 0, SWP_NOMOVE | SWP_NOSIZE | SWP_NOACTIVATE);
    }

    void Window::SetTransparency(bool transparent) {
        LONG_PTR exStyle = GetWindowLongPtrW(m_hwnd, GWL_EXSTYLE);
        if (transparent) {
            exStyle |= WS_EX_TRANSPARENT;
        } else {
            exStyle &= ~WS_EX_TRANSPARENT;
        }
        SetWindowLongPtrW(m_hwnd, GWL_EXSTYLE, exStyle);
    }

    LRESULT CALLBACK Window::WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
        // Forward to ImGui handler
        if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wParam, lParam)) {
            return true;
        }

        Window* window = reinterpret_cast<Window*>(GetWindowLongPtrW(hwnd, GWLP_USERDATA));

        switch (msg) {
        case WM_DESTROY:
            PostQuitMessage(0);
            return 0;

        case WM_CLOSE:
            PostQuitMessage(0);
            return 0;

        case WM_SIZE:
            if (window && wParam != SIZE_MINIMIZED) {
                window->m_width = LOWORD(lParam);
                window->m_height = HIWORD(lParam);
            }
            return 0;

        case WM_DPICHANGED:
            if (ImGui::GetIO().ConfigFlags & ImGuiConfigFlags_DpiEnableScaleViewports) {
                const RECT* suggested_rect = (RECT*)lParam;
                SetWindowPos(hwnd, nullptr,
                    suggested_rect->left, suggested_rect->top,
                    suggested_rect->right - suggested_rect->left,
                    suggested_rect->bottom - suggested_rect->top,
                    SWP_NOZORDER | SWP_NOACTIVATE);
            }
            return 0;
        }

        return DefWindowProcW(hwnd, msg, wParam, lParam);
    }

} // namespace HyperDock
