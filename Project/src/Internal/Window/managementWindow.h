#pragma once
#include<Windows.h>
#include<vector>
#include<cstdint>
#ifdef USE_IMGUI
#include"externals/imgui/imgui.h"
#include"externals/imgui/imgui_impl_dx12.h"
#include"externals/imgui/imgui_impl_win32.h"

extern IMGUI_IMPL_API LRESULT ImGui_ImplWin32_WndProcHandler(HWND hWnd, UINT msg, WPARAM wPram, LPARAM lParam);
#endif // USE_IMGUI
enum class WindowType {
	Main,
	Sub
};

struct WindowData {
	RECT wrc_;
	HWND hwnd_;

	WindowType type = WindowType::Sub;

	UINT pendingWidth_ = 0;
	UINT pendingHeight_ = 0;
	bool resizePending_ = false;

	uint16_t id;
};

class ManagementWindow {

	WNDCLASS wc_{};
	std::vector<WindowData> windows_{};

	static LRESULT CALLBACK WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam);
	WindowData* FindUrWindow(HWND hwnd);

public:
	void Initialize(int kWindowWidth, int kWindowHeight);
	void GenerateWindow(int kWindowWidth, int kWindowHeight);
	void SetWindowSize(unsigned int index, int windowWidth, int windowHeight);
	void Release();
	void GUI();

	HWND GetHwnd(unsigned int i);
	RECT GetRect(unsigned int i);
	bool& GetResizePending(unsigned int i);
	UINT GetPendingWidth(unsigned int i);
	UINT GetPendingHeight(unsigned int i);
	void SetResizePending(bool resizePending, unsigned int i);
	void SetWindowPendingWidth(UINT width, unsigned int i);
	void SetWindowPendingHeight(UINT height, unsigned int i);
};