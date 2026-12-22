#include "SceneFactory.h"
#include"Scene/Game/Game.h"
#include"Scene/Title/Title.h"
#include"Scene/Clear/Clear.h"
#include"Scene/Over/Over.h"
#include"Log/ManagementLog.h"
#include"externals/imgui/imgui.h"
#include"Scene/wrapper/SceneSystem.h"

std::unique_ptr<Scene> SceneFactory::CreateScene(const std::string& sceneName) {

	if (sceneName == "Title") {
		ManagementLog::Log("Title\n");
		return std::make_unique<Title>();
	}else if (sceneName == "Play") {
		ManagementLog::Log("Play\n");
		return std::make_unique<GameManager>();
	}else if (sceneName == "Clear") {
		ManagementLog::Log("Clear\n");
		return std::make_unique<Clear>();
	}else if (sceneName == "Over") {
		ManagementLog::Log("Over\n");
		return std::make_unique<Over>();
	}

	ManagementLog::Log("Scene null\n");
	return nullptr;
}

void SceneFactory::Gui() {
#ifdef USE_IMGUI
	ImGui::Begin("SceneChange");
	auto getter = [](void* data, int index) -> const char* {
		const auto* scenes = static_cast<const Scenetable*>(data);
		return scenes[index].name;
		};

	if (ImGui::Combo(
		"Scene",
		&sceneName_,
		getter,
		table.data(),
		static_cast<int>(table.size()))) {
		SceneSystem::Set(table[sceneName_].name);
	}

	ImGui::End();
#endif

}