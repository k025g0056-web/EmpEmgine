#include "SceneFactory.h"
#include"Scene/Game/Game.h"
#include"Scene/Title/Title.h"
#include"Scene/Clear/Clear.h"
#include"Scene/Over/Over.h"
#include"externals/imgui/imgui.h"
#include"Log/ManagementLog.h"

std::unique_ptr<Scene> SceneFactory::CrateScene(SceneName scene) {
	switch (scene) {
	case SceneName::Title:
		ManagementLog::Log("Title");
		return std::make_unique<Title>();
		break;
	case SceneName::Play:
		ManagementLog::Log("play");
		return std::make_unique<GameManager>();
		break;
	case SceneName::Clear:
		ManagementLog::Log("clear");
		return std::make_unique<Clear>();
		break;
	case SceneName::over:
		ManagementLog::Log("over");
		return std::make_unique<Over>();
		break;
	default:
		ManagementLog::Log("Scene null");
		return nullptr;
		break;
	}

}