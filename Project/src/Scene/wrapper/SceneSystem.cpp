#include"SceneSystem.h"
#include "Scene/Manager/SceneManager.h"

void SceneSystem::Set(const std::string& name) {
	SceneManager::GetInstance()->BookingScene(name);
}

Camera3d* SceneSystem::GetCamera() {
	return SceneManager::GetInstance()->GetCamera();
}

void SceneSystem::SetHeight(int height) {
	SceneManager::GetInstance()->SetHeight(height);
}

void SceneSystem::SetWidth(int width) {
	SceneManager::GetInstance()->SetWidth(width);
}