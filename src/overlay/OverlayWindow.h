#pragma once
#include <Windows.h>

class OverlayWindow {
public:
	OverlayWindow();
	~OverlayWindow();

	bool Create();
	void Destroy();

	HWND GetHwnd() const { return hwnd;  }

private:
	HWND hwnd = nullptr;
	static LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam);
};