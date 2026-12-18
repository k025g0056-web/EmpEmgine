#pragma once
#include"Scene/Base/SceneBase.h"
#include<memory>//どうせ後々使うので入れておく
#include"appObj/Camera/Controller/CameraController.h"
#include"appObj/3DModels/I3DModels.h"

class GameManager :public Scene {
	int plane_{};
	int terrainModel_{};
	int myCharactorHandle_;
	std::unique_ptr<I3DModels>monsterBall;
	std::unique_ptr<I3DModels>terrain_;
public:

	void Initialize() override;

	void Update() override;

	void Draw() override;

	GameManager();
	~GameManager() = default;
	GameManager(const GameManager&) = delete;
	GameManager& operator=(const GameManager&) = delete;
private:
	DebugCamera debugCamera_;
};
