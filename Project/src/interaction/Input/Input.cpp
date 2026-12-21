#define DIRECTINPUT_VERSION 0x0800
#include"Input.h"
#pragma comment(lib,"dinput8.lib")
#pragma comment(lib,"dxguid.lib")
#pragma comment(lib,"xinput.lib")
#include <Windows.h>
#include<cassert>

Input* Input::GetInstance() {
	static Input instance_;
	return &instance_;
}

KeyBoard* Input::GetKeyBoard() { 
	return KeyBoard::GetInstance();
}

Mouse* Input::GetMouse() { 
	return Mouse::GetInstance();
}

Pad* Input::GetPad() {
	return Pad::GetInstance();
}

void Input::InputAllUpdate() {
	GetKeyBoard()->Update();
	GetMouse()->Update();
	GetPad()->Update();
}

void Input::Initialize(HWND hwnd) {
	directInput_ = GetKeyBoard()->Initialize(hwnd, directInput_);
	GetMouse()->Initialize(hwnd, directInput_);
}

void Input::Finalize() {
	GetKeyBoard()->Finalize();
	GetMouse()->Finalize();
	if (directInput_) {
		directInput_.Reset();
		directInput_ = nullptr;
	}
}