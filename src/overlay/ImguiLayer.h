#pragma once
#include <Windows.h>
#include <d3d11.h>

class ImguiLayer {
public:
	static void Init(HWND hwnd, ID3D11Device* dev, ID3D11DeviceContext* ctx);
	static void Shutdown();
	static void Begin();
	static void End();
private:
	static ID3D11Device* s_device;
	static ID3D11DeviceContext* s_context;
};