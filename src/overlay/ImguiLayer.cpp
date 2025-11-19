#include "ImguiLayer.h"
#include <imgui.h>
#include "imgui_impl_win32.h"
#include "imgui_impl_dx11.h"

ID3D11Device* ImguiLayer::s_device = nullptr;
ID3D11DeviceContext* ImguiLayer::s_context = nullptr;

void ImguiLayer::Init(HWND hwnd, ID3D11Device* dev, ID3D11DeviceContext* ctx)
{
	s_device = dev;
	s_context = ctx;

	IMGUI_CHECKVERSION();
	ImGui::CreateContext();
	ImGuiIO& io = ImGui::GetIO();
	(void)io;

	ImGuiStyle& style = ImGui::GetStyle();
	style.WindowRounding = 0.0f;
	style.WindowBorderSize = 0.0f;
	style.WindowPadding = ImVec2(0, 0);

	ImVec4* colors = style.Colors;
	colors[ImGuiCol_WindowBg].w = 0.0f;
	colors[ImGuiCol_ChildBg].w = 0.0f;
	colors[ImGuiCol_PopupBg].w = 0.0f;

	ImGui::StyleColorsDark();

	ImGui_ImplWin32_Init(hwnd);
	ImGui_ImplDX11_Init(s_device, s_context);
}

void ImguiLayer::Shutdown()
{
	ImGui_ImplDX11_Shutdown();
	ImGui_ImplWin32_Shutdown();
	ImGui::DestroyContext();
	s_device = nullptr;
	s_context = nullptr;
}

void ImguiLayer::Begin()
{
	ImGuiIO& io = ImGui::GetIO();
	io.ConfigFlags |= ImGuiConfigFlags_NoMouseCursorChange;
	io.MouseDrawCursor = false;
	io.WantCaptureMouse = false;
	io.WantCaptureKeyboard = false;
	ImGui_ImplDX11_NewFrame();
	ImGui_ImplWin32_NewFrame();
	ImGui::NewFrame();
}

void ImguiLayer::End()
{
	ImGui::Render();
	ImGui_ImplDX11_RenderDrawData(ImGui::GetDrawData());
}