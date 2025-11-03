#pragma once

#include "Common.h"

namespace HyperDock {

    class Renderer {
    public:
        Renderer();
        ~Renderer();

        bool Initialize(HWND hwnd, int width, int height);
        void Shutdown();

        void BeginFrame();
        void EndFrame();

        void Resize(int width, int height);

        ID3D11Device* GetDevice() const { return m_device; }
        ID3D11DeviceContext* GetContext() const { return m_context; }
        IDXGISwapChain* GetSwapChain() const { return m_swapChain; }

    private:
        bool CreateDeviceAndSwapChain(HWND hwnd, int width, int height);
        bool CreateRenderTarget();
        void CleanupRenderTarget();

        ID3D11Device* m_device;
        ID3D11DeviceContext* m_context;
        IDXGISwapChain* m_swapChain;
        ID3D11RenderTargetView* m_renderTargetView;

        int m_width;
        int m_height;
        bool m_isInitialized;
    };

} // namespace HyperDock
