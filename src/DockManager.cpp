#include "HyperDock/DockManager.h"
#include "HyperDock/Renderer.h"
#include <shellapi.h>

namespace HyperDock {

    DockManager::DockManager()
        : m_renderer(nullptr)
        , m_dockX(0)
        , m_dockY(0)
        , m_dockWidth(800)
        , m_dockHeight(DOCK_DEFAULT_HEIGHT)
        , m_isInitialized(false)
    {
    }

    DockManager::~DockManager() {
        Shutdown();
    }

    bool DockManager::Initialize(Renderer* renderer) {
        if (m_isInitialized) {
            return true;
        }

        m_renderer = renderer;
        m_isInitialized = true;

        return true;
    }

    void DockManager::Shutdown() {
        m_icons.clear();
        m_isInitialized = false;
    }

    void DockManager::Update(float deltaTime) {
        if (!m_isInitialized) {
            return;
        }

        UpdateIconAnimations(deltaTime);
        UpdateIconPositions();
    }

    void DockManager::Render() {
        if (!m_isInitialized) {
            return;
        }

        // Render dock background
        ImDrawList* drawList = ImGui::GetBackgroundDrawList();

        // Draw dock background with rounded corners
        ImVec2 dockPos(static_cast<float>(m_dockX), static_cast<float>(m_dockY));
        ImVec2 dockSize(static_cast<float>(m_dockWidth), static_cast<float>(m_dockHeight));

        drawList->AddRectFilled(
            dockPos,
            ImVec2(dockPos.x + dockSize.x, dockPos.y + dockSize.y),
            IM_COL32(30, 30, 35, 200),
            15.0f
        );

        // Draw icons
        for (const auto& icon : m_icons) {
            float iconSize = ICON_SIZE * icon->scale;
            ImVec2 iconPos(icon->x - iconSize * 0.5f, icon->y - iconSize * 0.5f);
            ImVec2 iconMax(iconPos.x + iconSize, iconPos.y + iconSize);

            // Draw icon background
            if (icon->isHovered) {
                drawList->AddRectFilled(
                    ImVec2(iconPos.x - 5, iconPos.y - 5),
                    ImVec2(iconMax.x + 5, iconMax.y + 5),
                    IM_COL32(60, 60, 70, 150),
                    8.0f
                );
            }

            // Draw icon (placeholder rectangle for now)
            drawList->AddRectFilled(
                iconPos,
                iconMax,
                IM_COL32(100, 150, 200, static_cast<int>(icon->alpha * 255)),
                5.0f
            );

            // Draw running indicator
            if (icon->isRunning) {
                float dotSize = 4.0f;
                ImVec2 dotPos(icon->x - dotSize * 0.5f, iconMax.y + 8);
                drawList->AddCircleFilled(dotPos, dotSize, IM_COL32(100, 200, 255, 255));
            }
        }
    }

    void DockManager::AddPinnedApp(const std::wstring& name, const std::wstring& executablePath) {
        auto icon = std::make_unique<AppIcon>();
        icon->name = name;
        icon->executablePath = executablePath;
        icon->isPinned = true;

        // Extract icon from executable
        SHFILEINFOW sfi = {};
        SHGetFileInfoW(
            executablePath.c_str(),
            0,
            &sfi,
            sizeof(sfi),
            SHGFI_ICON | SHGFI_LARGEICON
        );
        icon->icon = sfi.hIcon;

        m_icons.push_back(std::move(icon));
    }

    void DockManager::RemoveApp(size_t index) {
        if (index < m_icons.size()) {
            m_icons.erase(m_icons.begin() + index);
        }
    }

    void DockManager::UpdateRunningApps() {
        // TODO: Enumerate running applications and update icons
        // This will be implemented later with proper Windows API calls
    }

    void DockManager::UpdateIconPositions() {
        if (m_icons.empty()) {
            return;
        }

        int totalWidth = static_cast<int>(m_icons.size()) * (ICON_SIZE + DOCK_PADDING);
        int startX = m_dockX + (m_dockWidth - totalWidth) / 2;

        for (size_t i = 0; i < m_icons.size(); ++i) {
            float targetX = static_cast<float>(startX + i * (ICON_SIZE + DOCK_PADDING) + ICON_SIZE / 2);
            float targetY = static_cast<float>(m_dockY + m_dockHeight / 2);

            // Smooth position interpolation
            m_icons[i]->x += (targetX - m_icons[i]->x) * ANIMATION_SPEED;
            m_icons[i]->y += (targetY - m_icons[i]->y) * ANIMATION_SPEED;
        }
    }

    void DockManager::UpdateIconAnimations(float deltaTime) {
        for (auto& icon : m_icons) {
            // Smooth scale interpolation
            float scaleDiff = icon->targetScale - icon->scale;
            icon->scale += scaleDiff * ANIMATION_SPEED;

            // Clamp scale
            icon->scale = std::clamp(icon->scale, 0.8f, MAGNIFICATION_SCALE);
        }
    }

    void DockManager::UpdateMagnification(int mouseX, int mouseY) {
        for (auto& icon : m_icons) {
            float dx = mouseX - icon->x;
            float dy = mouseY - icon->y;
            float distance = std::sqrt(dx * dx + dy * dy);

            // Calculate magnification based on distance
            float maxDistance = 100.0f;
            if (distance < maxDistance) {
                float factor = 1.0f - (distance / maxDistance);
                icon->targetScale = 1.0f + factor * (MAGNIFICATION_SCALE - 1.0f);
                icon->isHovered = true;
            } else {
                icon->targetScale = 1.0f;
                icon->isHovered = false;
            }
        }
    }

    void DockManager::HandleMouseMove(int x, int y) {
        UpdateMagnification(x, y);
    }

    void DockManager::HandleClick(int x, int y) {
        // Check if any icon was clicked
        for (const auto& icon : m_icons) {
            float iconSize = ICON_SIZE * icon->scale;
            float halfSize = iconSize * 0.5f;

            if (x >= icon->x - halfSize && x <= icon->x + halfSize &&
                y >= icon->y - halfSize && y <= icon->y + halfSize) {

                // Launch application
                ShellExecuteW(
                    nullptr,
                    L"open",
                    icon->executablePath.c_str(),
                    nullptr,
                    nullptr,
                    SW_SHOWNORMAL
                );
                break;
            }
        }
    }

    bool DockManager::LoadIconTexture(AppIcon& appIcon) {
        // TODO: Convert HICON to DirectX texture
        // This will be implemented later
        return false;
    }

    ID3D11ShaderResourceView* DockManager::CreateTextureFromIcon(HICON icon) {
        // TODO: Create DirectX texture from HICON
        // This will be implemented later
        return nullptr;
    }

} // namespace HyperDock
