#pragma once

#include "Common.h"

namespace HyperDock {

    class Window {
    public:
        Window();
        ~Window();

        bool Initialize(int width, int height);
        void Shutdown();

        bool ProcessMessages();
        void Show();
        void Hide();

        HWND GetHandle() const { return m_hwnd; }
        int GetWidth() const { return m_width; }
        int GetHeight() const { return m_height; }

        void SetPosition(int x, int y);
        void SetSize(int width, int height);
        void SetAlwaysOnTop(bool onTop);
        void SetTransparency(bool transparent);

    private:
        static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
        void RegisterWindowClass();
        void CreateWindowHandle(int width, int height);
        void SetupTransparency();
        void PositionAtBottom();

        HWND m_hwnd;
        WNDCLASSEXW m_wc;
        int m_width;
        int m_height;
        bool m_isInitialized;
    };

} // namespace HyperDock
