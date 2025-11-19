#include "Renderer.h"
#include <dxgi.h>
#include <d3d11.h>

bool Renderer::Init(HWND hwnd)
{
	DXGI_SWAP_CHAIN_DESC sd{};
	sd.BufferCount = 1;
	sd.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;
	sd.BufferDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;
	sd.OutputWindow = hwnd;
	sd.SampleDesc.Count = 1;
	sd.Windowed = TRUE;
	sd.SwapEffect = DXGI_SWAP_EFFECT_DISCARD;

	UINT flags = 0;

	HRESULT hr = D3D11CreateDeviceAndSwapChain(
		nullptr, D3D_DRIVER_TYPE_HARDWARE, nullptr, flags,
		nullptr, 0, D3D11_SDK_VERSION,
		&sd, &swapChain, &device, nullptr, &context
	);

	if (FAILED(hr))
		return false;

	Microsoft::WRL::ComPtr<ID3D11Texture2D> backbuffer;
	swapChain->GetBuffer(0, IID_PPV_ARGS(&backbuffer));
	device->CreateRenderTargetView(backbuffer.Get(), nullptr, &rtv);
	
	return true;
}

void Renderer::BeginFrame()
{
	float clear[4] = { 0.0f, 0.0f, 0.0f, 0.0f };
	context->OMSetRenderTargets(1, rtv.GetAddressOf(), nullptr);
	context->ClearRenderTargetView(rtv.Get(), clear);
}

void Renderer::EndFrame()
{
	swapChain->Present(1, 0);
}

void Renderer::Shutdown()
{
	rtv.Reset();
	swapChain.Reset();
	context.Reset();
	device.Reset();
}