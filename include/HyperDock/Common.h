#pragma once

#include <Windows.h>
#include <d3d11.h>
#include <dxgi.h>
#include <d3dcompiler.h>
#include <dwmapi.h>

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>
#include <functional>
#include <chrono>
#include <algorithm>
#include <optional>

// ImGui
#include "imgui.h"
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

// Link libraries
#pragma comment(lib, "d3d11.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "d3dcompiler.lib")
#pragma comment(lib, "dwmapi.lib")
#pragma comment(lib, "comctl32.lib")

namespace HyperDock {

    // Types
    using TimePoint = std::chrono::steady_clock::time_point;
    using Duration = std::chrono::duration<float>;

    // Constants
    constexpr int DOCK_DEFAULT_HEIGHT = 80;
    constexpr int DOCK_PADDING = 10;
    constexpr int ICON_SIZE = 64;
    constexpr float MAGNIFICATION_SCALE = 1.5f;
    constexpr float ANIMATION_SPEED = 0.15f;
    constexpr int TARGET_FPS = 60;

    // Utility macros
    #define HD_SAFE_RELEASE(p) { if(p) { (p)->Release(); (p) = nullptr; } }

    // Check HRESULT and log error
    inline bool CheckHR(HRESULT hr, const char* context) {
        if (FAILED(hr)) {
            char buffer[512];
            sprintf_s(buffer, "HRESULT failed at %s: 0x%08X\n", context, hr);
            OutputDebugStringA(buffer);
            return false;
        }
        return true;
    }

} // namespace HyperDock
