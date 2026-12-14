#pragma once
#define WIN32_LEAN_AND_MEAN
#include "core/FrameWork/FrameWork.h"
#include<Windows.h>
class GameMain :public FrameWork{


public:
	void Initialize(int kWindowWidth, int kWindowHeight, SceneName scene)override;
	
	void Update()override;

	void Draw()override;

	void SetScene()override;

	bool EndRequest()override;
};

