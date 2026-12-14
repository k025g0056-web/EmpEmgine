#pragma once
class FrameWork{
protected:
	int windowWidth = 0;
	int windowHeight = 0;
	virtual void Initialize() = 0;
	virtual void Update() = 0;
	virtual void Draw() = 0;
	virtual void SetScene() = 0;
	virtual bool EndRequest() = 0;
public:
	
	void Run();
	virtual ~FrameWork() = default;
};

