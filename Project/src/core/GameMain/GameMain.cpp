#include "GameMain.h"
#include"Scene/Manager/SceneManager.h"
#include"Scene/Factory/SceneFactory.h"

constexpr WindowConfig kWindowConfig{ 1280,720 };

GameMain::GameMain():FrameWork(kWindowConfig){}

void GameMain::Initialize(const WindowConfig& config) {
	scenefactory_ = std::make_unique<SceneFactory>();
	SceneManager::GetInstance()->SetSceneFactory(scenefactory_);
	SceneManager::GetInstance()->Initialize(config.width,config.height,"Play");
}

void GameMain::Update() {
	SceneManager::GetInstance()->Update();
}

void GameMain::Draw() {
	SceneManager::GetInstance()->Draw();
}

void GameMain::SetScene() {
	SceneManager::GetInstance()->SetScene();
}

bool GameMain::EndRequest() {
	return SceneManager::GetInstance()->EndManagement();
}