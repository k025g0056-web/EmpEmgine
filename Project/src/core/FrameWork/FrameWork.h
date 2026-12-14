#pragma once
#include"DataModel/SceneName.h"

class FrameWork{
protected:
public:
	virtual void Initialize(int kWindowWidth, int kWindowHeight, SceneName scene) = 0;
	virtual void Update() = 0;
	virtual void Draw() = 0;
	virtual void SetScene() = 0;
	virtual bool EndRequest() = 0;
	void Run();
	virtual ~FrameWork() = default;
};

