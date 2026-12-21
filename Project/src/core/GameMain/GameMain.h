#pragma once
#define WIN32_LEAN_AND_MEAN
#include "core/FrameWork/FrameWork.h"
#include<Windows.h>
#include"Scene/Abstract/AbstractSceneFactory.h"
#include<memory>

class GameMain :public FrameWork{
public:
	GameMain();

	void Initialize(const WindowConfig& config)override;
	
	void Update()override;

	void Draw()override;

	void SetScene()override;

	bool EndRequest()override;
};

