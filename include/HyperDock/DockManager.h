#pragma once

#include "Common.h"
#include "AppIcon.h"

namespace HyperDock {

    class Renderer;

    class DockManager {
    public:
        DockManager();
        ~DockManager();

        bool Initialize(Renderer* renderer);
        void Shutdown();

        void Update(float deltaTime);
        void Render();

        void AddPinnedApp(const std::wstring& name, const std::wstring& executablePath);
        void RemoveApp(size_t index);

        void UpdateRunningApps();
        void HandleMouseMove(int x, int y);
        void HandleClick(int x, int y);

    private:
        void UpdateIconPositions();
        void UpdateIconAnimations(float deltaTime);
        void UpdateMagnification(int mouseX, int mouseY);

        bool LoadIconTexture(AppIcon& appIcon);
        ID3D11ShaderResourceView* CreateTextureFromIcon(HICON icon);

        Renderer* m_renderer;
        std::vector<std::unique_ptr<AppIcon>> m_icons;

        int m_dockX;
        int m_dockY;
        int m_dockWidth;
        int m_dockHeight;

        bool m_isInitialized;
    };

} // namespace HyperDock
