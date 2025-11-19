#include "OverlayApp.h"
#include "ImguiLayer.h"
#include "BaseUtilites.h"
#include <imgui.h>

bool OverlayApp::Init()
{
	if (!window.Create())
		return false;

	if (!renderer.Init(window.GetHwnd()))
		return false;

	ImguiLayer::Init(window.GetHwnd(), renderer.GetDevice(), renderer.GetContext());

	return true;
}

void OverlayApp::Run()
{
	MSG msg = {};
	HWND genshin = FindWindowW(L"UnityWndClass", NULL);

	while (running)
	{
		while (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{
			if (msg.message == WM_QUIT)
				running = false;

			TranslateMessage(&msg);
			DispatchMessage(&msg);
		}

		if (genshin)
		{
			RECT rc;
			GetClientRect(genshin, &rc);
			
			int w = rc.right - rc.left;
			int h = rc.bottom - rc.top;

			SetWindowPos(window.GetHwnd(), nullptr, 0, 0, w, h, SWP_NOZORDER);
		}

		renderer.BeginFrame();

		ImguiLayer::Begin();
		DrawBaseWindow();
		ImguiLayer::End();

		renderer.EndFrame();
	}
}

void OverlayApp::Shutdown()
{
	ImguiLayer::Shutdown();
	renderer.Shutdown();
	window.Destroy();
}

void OverlayApp::BeginFrame()
{
	ImguiLayer::Begin();
}

void OverlayApp::EndFrame()
{
	ImguiLayer::End();
}

void OverlayApp::DrawDebugWindow()
{
	/*
	ImGui::SetNextWindowBgAlpha(0.0f);
	ImGuiWindowFlags flags = ImGuiWindowFlags_NoTitleBar
		| ImGuiWindowFlags_NoResize
		| ImGuiWindowFlags_NoMove
		| ImGuiWindowFlags_NoScrollbar
		| ImGuiWindowFlags_NoSavedSettings
		| ImGuiWindowFlags_NoCollapse
		| ImGuiWindowFlags_NoBringToFrontOnFocus;
	*/
	ImGui::Begin("Test overlay!");
	ImGui::SetWindowSize({ 240, 128 });
	ImGui::SetWindowPos({ 1920 / 2, 1080 / 2 });
	ImGui::Text("Hello, from C++ overlay!");
	ImGui::Text("This is HoyoSyncLoader!");
	ImGui::Button("Press me!", {80, 20});
	ImGui::End();
}

void OverlayApp::DrawBaseWindow()
{
	ImGui::Begin("System Information | HoYoSyncLoader!");
	ImGui::Text("Genshin Impact:\nFPS: %.1f\nCPU: %s\nGPU: %s\nRAM: %s",
		BaseUtilites::GetGenshinGameFPS(),
		BaseUtilites::GetSystemProccessor(),
		BaseUtilites::GetSystemVideoCard(),
		BaseUtilites::GetSystemRAM()
	);
	ImGui::SetWindowSize({ 320, 100 });
	ImGui::SetWindowPos({ 0,0 });
	ImGui::End();
}

/*
void OverlayApp::CreateImGuiFPS(float x, float y, float w, float h)
{
	ImGui::Begin("FPS");
	ImGui::SetWindowSize({ w, h });
	ImGui::SetWindowPos({ x, y });
	ImGui::Text("FPS: %.1f");
	ImGui::End();
}
*/