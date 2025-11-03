#include "HyperDock/Application.h"
#include <Windows.h>

int WINAPI wWinMain(
    _In_ HINSTANCE hInstance,
    _In_opt_ HINSTANCE hPrevInstance,
    _In_ LPWSTR lpCmdLine,
    _In_ int nShowCmd)
{
    // Enable DPI awareness
    SetProcessDpiAwarenessContext(DPI_AWARENESS_CONTEXT_PER_MONITOR_AWARE_V2);

    try {
        HyperDock::Application app;

        if (!app.Initialize()) {
            MessageBoxW(nullptr, L"Failed to initialize HyperDock", L"Error", MB_OK | MB_ICONERROR);
            return -1;
        }

        app.Run();
    }
    catch (const std::exception& e) {
        // Convert error message to wide string
        int size = MultiByteToWideChar(CP_UTF8, 0, e.what(), -1, nullptr, 0);
        std::wstring errorMsg(size, L'\0');
        MultiByteToWideChar(CP_UTF8, 0, e.what(), -1, &errorMsg[0], size);

        MessageBoxW(nullptr, errorMsg.c_str(), L"Fatal Error", MB_OK | MB_ICONERROR);
        return -1;
    }

    return 0;
}
