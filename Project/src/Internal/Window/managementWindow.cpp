#include"managementWindow.h"
#include<algorithm>

void ManagementWindow::Initialize(int windowWidth, int windowHeight) {
	windows_.emplace_back();
	auto& window = windows_.back();
	window.type = WindowType::Main;
	wc_ = {};
	//ウィンドウプロージャ
	wc_.lpfnWndProc = WindowProc;
	//ウィンドウクラス名（何でもいい）
	wc_.lpszClassName = L"CG2WindowClass";
	//インスタンスハンドル
	wc_.hInstance = GetModuleHandle(nullptr);
	//カーソル
	wc_.hCursor = LoadCursor(nullptr, IDC_ARROW);

	//ウィンドウクラスを登録する
	RegisterClass(&wc_);

	//ウィンドウサイズを表す構造体にクライアント領域を入れる
	window.wrc_ = { 0,0,windowWidth,windowHeight };
	//クライアント領域を元に実際のサイズをwrcに変更してもらう
	AdjustWindowRect(&window.wrc_, WS_OVERLAPPEDWINDOW, true);

	HMENU menu = CreateMenu();
	HMENU fileMenu = CreatePopupMenu();
	AppendMenu(fileMenu, MF_STRING, 1, L"終了");
	AppendMenu(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(fileMenu), L"ファイル");


	window.hwnd_ = CreateWindow(
		wc_.lpszClassName,//利用するクラス名
		L"CG2",//タイトルバーの文字
		WS_OVERLAPPEDWINDOW,//よく見るウィンドウスタイル
		CW_USEDEFAULT,//表示X座標（Windowsに任せる）
		CW_USEDEFAULT,//表示Y座標（WindowsOSに任せる）
		window.wrc_.right - window.wrc_.left,//ウィンドウ横幅
		window.wrc_.bottom - window.wrc_.top,//ウィンドウ縦幅
		nullptr,//親ウィンドウハンドル
		menu,//メニューハンドル
		wc_.hInstance,//インスタンスハンドル
		this);//オプション

	//ウィンドウを表示する
	ShowWindow(window.hwnd_, SW_SHOW);
}

void ManagementWindow::GenerateWindow(int windowWidth, int windowHeight) {
	WindowData window{};

	window.wrc_ = { 0,0,windowWidth,windowHeight };
	AdjustWindowRect(&window.wrc_, WS_OVERLAPPEDWINDOW, true);

	HMENU menu = CreateMenu();
	HMENU fileMenu = CreatePopupMenu();
	AppendMenu(fileMenu, MF_STRING, 1, L"終了");
	AppendMenu(menu, MF_POPUP, reinterpret_cast<UINT_PTR>(fileMenu), L"ファイル");

	window.hwnd_ = CreateWindow(
		wc_.lpszClassName,
		L"CG2",
		WS_OVERLAPPEDWINDOW,
		CW_USEDEFAULT,
		CW_USEDEFAULT,
		window.wrc_.right - window.wrc_.left,
		window.wrc_.bottom - window.wrc_.top,
		nullptr,
		menu,
		wc_.hInstance,
		this
	);

	RECT clientRect{};
	if (GetClientRect(window.hwnd_, &clientRect)) {
		const UINT width =
			static_cast<UINT>(clientRect.right - clientRect.left);
		const UINT height =
			static_cast<UINT>(clientRect.bottom - clientRect.top);

		if (width > 0 && height > 0) {
			window.pendingWidth_ = width;
			window.pendingHeight_ = height;
			window.resizePending_ = true;
		}
	}

	ShowWindow(window.hwnd_, SW_SHOW);
	window.id = static_cast<uint32_t>(windows_.size());
	windows_.push_back(window);
}

void ManagementWindow::SetWindowSize(unsigned int index, int windowWidth, int windowHeight) {
	if (index >= windows_.size()) {
		return;
	}

	auto& window = windows_[index];

	RECT rc = { 0,0,windowWidth,windowHeight };
	AdjustWindowRect(&rc, WS_OVERLAPPEDWINDOW, true);

	SetWindowPos(
		window.hwnd_,
		nullptr,
		0, 0,
		rc.right - rc.left,
		rc.bottom - rc.top,
		SWP_NOMOVE | SWP_NOZORDER);

	window.wrc_ = rc;

}

HWND ManagementWindow::GetHwnd(unsigned int index) {
	if (index >= windows_.size()) {
		return nullptr;
	}

	return windows_[index].hwnd_;
}

RECT ManagementWindow::GetRect(unsigned int index) {
	if (index >= windows_.size()) {
		return RECT{};
	}

	return windows_[index].wrc_;
}

LRESULT CALLBACK ManagementWindow::WindowProc(HWND hwnd, UINT msg, WPARAM wparam, LPARAM lparam) {
	// WM_NCCREATEでインスタンスポインタをウィンドウに紐づける
	if (msg == WM_NCCREATE) {
		auto* createStruct = reinterpret_cast<CREATESTRUCT*>(lparam);
		auto* self = static_cast<ManagementWindow*>(createStruct->lpCreateParams);

		SetWindowLongPtr(
			hwnd,
			GWLP_USERDATA,
			reinterpret_cast<LONG_PTR>(self));
	}

#ifdef USE_IMGUI
	// マクロ（#ifdefなど）は必ず独立した行に記述する必要があります
	if (ImGui_ImplWin32_WndProcHandler(hwnd, msg, wparam, lparam)) {
		return true;
	}
#endif // USE_IMGUI
	auto* self = reinterpret_cast<ManagementWindow*>(GetWindowLongPtr(hwnd, GWLP_USERDATA));

	// メッセージに応じてゲーム固有の処理を行う
	switch (msg) {
		// ウィンドウが破棄された
	case WM_DESTROY:

		if (self) {
			if (hwnd == self->GetHwnd(0)) {
				PostQuitMessage(0);
			}

			if (auto* window = self->FindUrWindow(hwnd)) {
				window->hwnd_ = nullptr;
			}
		}

		return 0;

	case WM_COMMAND:
		if (LOWORD(wparam) == 1) {
			DestroyWindow(hwnd);
		}
		return 0;

	case WM_SIZE:
		// インスタンスポインタを取り出す
		if (!self || wparam == SIZE_MINIMIZED) {
			return 0;
		}

		auto* window = self->FindUrWindow(hwnd);

		if (!window) {
			return 0;
		}

		RECT clientRect{};
		if (GetClientRect(hwnd, &clientRect)) {
			const UINT width =
				static_cast<UINT>(clientRect.right - clientRect.left);
			const UINT height =
				static_cast<UINT>(clientRect.bottom - clientRect.top);

			if (width > 0 && height > 0) {
				window->pendingWidth_ = width;
				window->pendingHeight_ = height;
				window->resizePending_ = true;
			}
		}

		return 0;
	}

	return DefWindowProc(hwnd, msg, wparam, lparam);
}

void ManagementWindow::Release() {
	for (auto& window : windows_) {
		if (window.hwnd_) {
			DestroyWindow(window.hwnd_);
		}
	}
}

bool& ManagementWindow::GetResizePending(unsigned int i) {
	return windows_[i].resizePending_; 
}

UINT ManagementWindow::GetPendingWidth(unsigned int i) {
	return  windows_[i].pendingWidth_;
}

UINT ManagementWindow::GetPendingHeight(unsigned int i) {
	return  windows_[i].pendingHeight_;
}

void ManagementWindow::SetResizePending(bool resizePending, unsigned int i) {
	windows_[i].resizePending_ = resizePending;
}

void ManagementWindow::SetWindowPendingWidth(UINT width, unsigned int i) {
	windows_[i].pendingWidth_ = width;
}

void ManagementWindow::SetWindowPendingHeight(UINT height, unsigned int i) {
	windows_[i].pendingHeight_ = height;
}

void ManagementWindow::GUI() {
#ifdef USE_IMGUI
	ImGui::Begin("window");
	if (ImGui::Button("more Window")) {
		GenerateWindow(1280, 720);
	}

	ImGui::End();
#endif // USE_IMGUI

}

WindowData* ManagementWindow::FindUrWindow(HWND hwnd) {
	auto it = std::find_if(windows_.begin(), windows_.end(),
		[hwnd](const WindowData& window) {
			return window.hwnd_ == hwnd;
		});
	if (it==windows_.end()) {
		return nullptr;
	}

	return &*it;
}