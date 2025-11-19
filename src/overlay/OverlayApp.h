#pragma once
#include "OverlayWindow.h"
#include "Renderer.h"
#include "OverlayAPI.h"
#include <chrono>

class OverlayApp : public OverlayAPI {
public:
	bool Init();
	void Run();
	void Shutdown();

	void BeginFrame() override;
	void EndFrame() override;
	void DrawDebugWindow() override;
	void DrawBaseWindow();
	// void CreateImGuiWindow(const char* title, float x, float y, float w, float h, const char* baseLabel);
	// void CreateImGuiFPS(float w, float h, float x, float y);

private:
	OverlayWindow window;
	Renderer renderer;

	bool running = true;
};