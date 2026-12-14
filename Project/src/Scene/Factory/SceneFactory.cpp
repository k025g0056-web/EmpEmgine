#include "SceneFactory.h"
#include"Scene/Game/Game.h"
#include"Scene/Title/Title.h"
#include"Scene/Clear/Clear.h"
#include"Scene/Over/Over.h"
#include"externals/imgui/imgui.h"
#include"Log/ManagementLog.h"

std::unique_ptr<Scene> SceneFactory::CreateScene(const std::string& sceneName) {

	if (sceneName== "Title") {
		ManagementLog::Log("Title");
		return std::make_unique<Title>();
	}else if ("Play") {
		ManagementLog::Log("Play");
		return std::make_unique<GameManager>();
	}else if ("Clear") {
		ManagementLog::Log("Clear");
		return std::make_unique<Clear>();
	}else if ("Over") {
		ManagementLog::Log("Over");
		return std::make_unique<Over>();
	}

	ManagementLog::Log("Scene null");
	return nullptr;
}