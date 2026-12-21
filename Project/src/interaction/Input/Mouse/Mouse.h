#pragma once
#include<Windows.h>
#include"MouseButton.h"
#include<dinput.h>
#include<wrl.h>
class Mouse {
	Microsoft::WRL::ComPtr<IDirectInputDevice8> mouse_ = nullptr;
	DIMOUSESTATE2 mouseState_{};
	DIMOUSESTATE2 preMouseState_{};
	int wheelDelta_ = 0;

	void WheelReset();
public:
	static Mouse* GetInstance();
	void Initialize(HWND hwnd, Microsoft::WRL::ComPtr<IDirectInput8> directInput);
	void Update();
	void Finalize();
	int GetMouseWheel()const;
	bool IsWheelUp()const;
	bool IsWheelDown()const;
	void SetWheel(int delta);
	bool IsMousePress(MouseButton button);
	bool IsMouseTrigger(MouseButton button);
	bool IsMouseRelease(MouseButton button);
private:
	Mouse() = default;
	Mouse(const Mouse&) = delete;
	Mouse& operator=(const Mouse&) = delete;
};