#pragma once

#include "Common.h"

namespace HyperDock {

    struct AppIcon {
        std::wstring name;
        std::wstring executablePath;
        HICON icon;
        ID3D11ShaderResourceView* texture;

        // Animation properties
        float scale;
        float targetScale;
        float alpha;

        // Position
        float x;
        float y;

        // State
        bool isPinned;
        bool isRunning;
        bool isHovered;

        AppIcon()
            : icon(nullptr)
            , texture(nullptr)
            , scale(1.0f)
            , targetScale(1.0f)
            , alpha(1.0f)
            , x(0.0f)
            , y(0.0f)
            , isPinned(false)
            , isRunning(false)
            , isHovered(false)
        {}

        ~AppIcon() {
            if (icon) {
                DestroyIcon(icon);
                icon = nullptr;
            }
            HD_SAFE_RELEASE(texture);
        }
    };

} // namespace HyperDock
