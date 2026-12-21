#pragma once
#include <Windows.h>
#include <dinput.h>
#include"KeyDiffine.h"
#include"KeyBoard/KeyBoard.h"
#include"Mouse/Mouse.h"
#include"Pad/Pad.h"

class Input {
	Microsoft::WRL::ComPtr<IDirectInput8>directInput_ = nullptr;
public:
	static Input* GetInstance();
	KeyBoard* GetKeyBoard();
	Mouse* GetMouse();
	Pad* GetPad();

	void InputAllUpdate();
	void Initialize(HWND hwnd);
	void Finalize();

private:
	Input() = default;
	Input(const Input&) = delete;
	Input& operator=(const Input&) = delete;
};