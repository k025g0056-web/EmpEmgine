#include "FrameWork.h"
#include"core/internal/EmpSystems.h"
#include"Scene/Manager/SceneManager.h"

void FrameWork::Initialize(int kWindowWidth, int kWindowHeight, SceneName scene) {
	EmpSystems::GetInstance()->Initialize(kWindowWidth, kWindowHeight);
	SceneManager::GetInstance()->Initialize(kWindowWidth, kWindowHeight, scene);
}

int FrameWork::ProcessMessage() {
	return EmpSystems::GetInstance()->ProcessMessage();
}

void FrameWork::Finalize() {
	EmpSystems::GetInstance()->Finalize();
}

void FrameWork::Begin() {
	SceneManager::GetInstance()->SetScene();
	EmpSystems::GetInstance()->Begin();
}

void FrameWork::End() {
	EmpSystems::GetInstance()->End();
}

bool FrameWork::EndManagement() {
	return SceneManager::GetInstance()->EndManagement();
}

void FrameWork::Process() {
	SceneManager::GetInstance()->Update();
	SceneManager::GetInstance()->Draw();
}

void FrameWork::Run() {

}