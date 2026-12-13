#pragma once
#include"DataModel/SceneName.h"
class FrameWork{
protected:
	void Initialize(int kWindowWidth, int kWindowHeight, SceneName scene);
	int ProcessMessage();
	void Finalize();
	void Begin();
	void End();
	bool EndManagement();
	void Process();
	void PostDraw();
	public:
	virtual void Run();
};

