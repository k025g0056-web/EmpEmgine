#pragma once
#include"DataModel/WindowConfig.h"

class FrameWork{
	WindowConfig config_;
protected:
	virtual void Initialize(const WindowConfig& config) = 0;
	virtual void Update() = 0;
	virtual void Draw() = 0;
	virtual void SetScene() = 0;
	virtual bool EndRequest() = 0;
public:
	explicit FrameWork(WindowConfig config) : config_(config) {}
	void Run();
	virtual ~FrameWork() = default;
};

