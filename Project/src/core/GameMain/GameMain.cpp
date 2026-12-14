#include "GameMain.h"
#include"core/wrapper/EmpEngine.h"
#include"Scene/Manager/SceneManager.h"

void GameMain::Initialize(int kWindowWidth, int kWindowHeight, SceneName scene) {
	FrameWork::Initialize(kWindowWidth, kWindowHeight, scene);
	SceneManager::GetInstance()->Initialize(kWindowWidth, kWindowHeight, scene);
}

void GameMain::Update() {
	FrameWork::Update();
	SceneManager::GetInstance()->Update();
}

void GameMain::Draw() {
	FrameWork::Draw();
	SceneManager::GetInstance()->Draw();
}

void GameMain::SetScene() {
	FrameWork::SetScene();
	SceneManager::GetInstance()->SetScene();
}

bool GameMain::EndRequest() {
	return SceneManager::GetInstance()->EndManagement();
}