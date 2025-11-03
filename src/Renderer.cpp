#include "HyperDock/Renderer.h"
#include <stdexcept>

namespace HyperDock {

    Renderer::Renderer()
        : m_device(nullptr)
        , m_context(nullptr)
        , m_swapChain(nullptr)
        , m_renderTargetView(nullptr)
        , m_width(0)
        , m_height(0)
        , m_isInitialized(false)
    {
    }

    Renderer::~Renderer() {
        Shutdown();
    }

    bool Renderer::Initialize(HWND hwnd, int width, int height) {
        if (m_isInitialized) {
            return true;
        }

        m_width = width;
        m_height = height;

        if (!CreateDeviceAndSwapChain(hwnd, width, height)) {
            return false;
        }

        if (!CreateRenderTarget()) {
            return false;
        }

        m_isInitialized = true;
        return true;
    }

    void Renderer::Shutdown() {
        CleanupRenderTarget();

        HD_SAFE_RELEASE(m_swapChain);
        HD_SAFE_RELEASE(m_context);
        HD_SAFE_RELEASE(m_device);

        m_isInitialized = false;
    }

    bool Renderer::CreateDeviceAndSwapChain(HWND hwnd, int width, int height) {
        DXGI_SWAP_CHAIN_DESC sd = {};
        sd.BufferCount = 2;
        sd.BufferDesc.Width = width;
        sd.BufferDesc.Height = height;
        sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
        sd.BufferDesc.RefreshRate.Numerator = 60;
        sd.BufferDesc.RefreshRate.Denominator = 1;
        sd.Flags = DXGI_SWAP_CHAIN_FLAG_ALLOW_MODE_SWITCH;
        sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
        sd.OutputWindow = hwnd;
        sd.SampleDesc.Count = 1;
        sd.SampleDesc.Quality = 0;
        sd.Windowed = TRUE;
        sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

        UINT createDeviceFlags = 0;
#ifdef _DEBUG
        createDeviceFlags |= D3D11_CREATE_DEVICE_DEBUG;
#endif

        D3D_FEATURE_LEVEL featureLevel;
        const D3D_FEATURE_LEVEL featureLevelArray[2] = {
            D3D_FEATURE_LEVEL_11_0,
            D3D_FEATURE_LEVEL_10_0,
        };

        HRESULT hr = D3D11CreateDeviceAndSwapChain(
            nullptr,
            D3D_DRIVER_TYPE_HARDWARE,
            nullptr,
            createDeviceFlags,
            featureLevelArray,
            2,
            D3D11_SDK_VERSION,
            &sd,
            &m_swapChain,
            &m_device,
            &featureLevel,
            &m_context
        );

        if (!CheckHR(hr, "D3D11CreateDeviceAndSwapChain")) {
            return false;
        }

        return true;
    }

    bool Renderer::CreateRenderTarget() {
        ID3D11Texture2D* pBackBuffer = nullptr;
        HRESULT hr = m_swapChain->GetBuffer(0, IID_PPV_ARGS(&pBackBuffer));

        if (!CheckHR(hr, "SwapChain::GetBuffer")) {
            return false;
        }

        hr = m_device->CreateRenderTargetView(pBackBuffer, nullptr, &m_renderTargetView);
        pBackBuffer->Release();

        if (!CheckHR(hr, "CreateRenderTargetView")) {
            return false;
        }

        m_context->OMSetRenderTargets(1, &m_renderTargetView, nullptr);

        // Setup viewport
        D3D11_VIEWPORT vp = {};
        vp.Width = static_cast<float>(m_width);
        vp.Height = static_cast<float>(m_height);
        vp.MinDepth = 0.0f;
        vp.MaxDepth = 1.0f;
        vp.TopLeftX = 0;
        vp.TopLeftY = 0;
        m_context->RSSetViewports(1, &vp);

        return true;
    }

    void Renderer::CleanupRenderTarget() {
        HD_SAFE_RELEASE(m_renderTargetView);
    }

    void Renderer::BeginFrame() {
        // Clear with transparent background
        float clearColor[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
        m_context->ClearRenderTargetView(m_renderTargetView, clearColor);
    }

    void Renderer::EndFrame() {
        m_swapChain->Present(1, 0); // VSync enabled
    }

    void Renderer::Resize(int width, int height) {
        if (!m_isInitialized) {
            return;
        }

        m_width = width;
        m_height = height;

        CleanupRenderTarget();

        HRESULT hr = m_swapChain->ResizeBuffers(
            0,
            width,
            height,
            DXGI_FORMAT_UNKNOWN,
            0
        );

        if (CheckHR(hr, "SwapChain::ResizeBuffers")) {
            CreateRenderTarget();
        }
    }

} // namespace HyperDock
