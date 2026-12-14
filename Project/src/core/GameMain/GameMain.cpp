#include "GameMain.h"
#include"Scene/Manager/SceneManager.h"
#include"DataModel/SceneName.h"

constexpr WindowConfig kWindowConfig{ 1280,720 };

GameMain::GameMain():FrameWork(kWindowConfig){}

void GameMain::Initialize(const WindowConfig& config) {
	SceneManager::GetInstance()->Initialize(config.width,config.height,SceneName::Play);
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