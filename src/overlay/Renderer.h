#pragma once
#include <d3d11.h>
#include <wrl.h>

class Renderer {
public:
	bool Init(HWND hwnd);
	void BeginFrame();
	void EndFrame();
	void Shutdown();

	ID3D11Device* GetDevice() const { return device.Get(); }
	ID3D11DeviceContext* GetContext() const { return context.Get(); }
private:
	Microsoft::WRL::ComPtr<ID3D11Device> device;
	Microsoft::WRL::ComPtr<ID3D11DeviceContext> context;
	Microsoft::WRL::ComPtr<IDXGISwapChain> swapChain;
	Microsoft::WRL::ComPtr<ID3D11RenderTargetView> rtv;

	void CreateRenderTarget();
	void CleanupRenderTarget();
};