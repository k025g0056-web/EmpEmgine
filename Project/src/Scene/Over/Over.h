#pragma once
#include"Scene/Base/SceneBase.h"

class Over :public Scene {

public:

	void Initialize() override;

	void Update() override;

	void Draw() override;

	Over();
	Over(const Over&) = delete;
	Over& operator=(const Over&) = delete;
};