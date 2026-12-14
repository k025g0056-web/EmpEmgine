#include"SceneSystem.h"
#include "Scene/Manager/SceneManager.h"

void SceneSystem::Set(const std::string& name) {
	SceneManager::GetInstance()->BookingScene(name);
}

Camera3d* SceneSystem::GetCamera() {
	return SceneManager::GetInstance()->GetCamera();
}
