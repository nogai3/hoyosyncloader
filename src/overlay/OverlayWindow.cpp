#include "OverlayWindow.h"

OverlayWindow::OverlayWindow() {}
OverlayWindow::~OverlayWindow() { Destroy(); }

LRESULT CALLBACK OverlayWindow::WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) 
{
	switch (msg) 
	{
	case WM_DESTROY:
		PostQuitMessage(0);
		return 0;
	}
	return DefWindowProc(hwnd, msg, wParam, lParam);
}

bool OverlayWindow::Create()
{
	WNDCLASS wc = {};
	wc.lpfnWndProc = WndProc;
	wc.hInstance = GetModuleHandle(nullptr);
	wc.lpszClassName = "HoyoSyncLoaderOverlay";
	wc.hCursor = LoadCursor(nullptr, IDC_ARROW);
	
	RegisterClass(&wc);

	DWORD style = WS_POPUP;
	DWORD exStyle = WS_EX_TOPMOST | WS_EX_LAYERED | WS_EX_TRANSPARENT; // | WS_EX_NOREDIRECTIONBITMAP;

	hwnd = CreateWindowEx(
		exStyle,
		wc.lpszClassName,
		wc.lpszClassName,    
		style,
		0, 0,
		GetSystemMetrics(SM_CXSCREEN),
		GetSystemMetrics(SM_CYSCREEN),
		nullptr, nullptr, wc.hInstance, nullptr
	);

	if (!hwnd)
		return false;

	SetLayeredWindowAttributes(hwnd, 0, 0, LWA_COLORKEY);
	ShowWindow(hwnd, SW_SHOW);
	return true;
}

void OverlayWindow::Destroy()
{
	if (hwnd)
	{
		DestroyWindow(hwnd);
		hwnd = nullptr;
	}
}