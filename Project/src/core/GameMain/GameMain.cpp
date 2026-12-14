#include "GameMain.h"
#include"Scene/Manager/SceneManager.h"
#include"DataModel/SceneName.h"


void GameMain::Initialize() {
	windowWidth = 1280;
	windowHeight = 720;
	SceneManager::GetInstance()->Initialize(windowWidth, windowHeight,SceneName::Play);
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