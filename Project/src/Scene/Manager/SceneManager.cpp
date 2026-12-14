#include "SceneManager.h"
#include"interaction/Input/Input.h"
#include"externals/imgui/imgui.h"
#include"Log/ManagementLog.h"
#include"core/internal/EmpSystems.h"
#include"Scene/Factory/SceneFactory.h"

SceneManager* SceneManager::GetInstance() {
	static SceneManager instance;
	return&instance;
}

SceneManager::SceneManager() {
	camera_ = std::make_unique<Camera3d>();
}

void SceneManager::Initialize(int windowWidth, int windowHeight, const std::string& sceneName) {
	windowWidth_ = windowWidth;
	windowHeight_ = windowHeight;
	camera_->Initialize();
	BookingScene(sceneName);
	SetScene();
}

void SceneManager::Update() {
#ifdef USE_IMGUI
	Gui();
#endif
	scene_->Update();
	camera_->Update(windowWidth_, windowHeight_);
}

void SceneManager::Draw() {
	scene_->Draw();
}

bool SceneManager::EndManagement() {
	// ESCキーが押されたらループを抜ける
	return (Input::GetInstance()->GetKeyBoard()->IsReleaseVk(MDK_ESCAPE));
}

void SceneManager::BookingScene(const std::string& sceneName) {
	next_ = sceneName;
}

void SceneManager::Gui() {
#ifdef USE_IMGUI
	ImGui::Begin("SceneChange");

	if (ImGui::Combo("Scene", &sceneName_, table.data()->name, 4)) {
		BookingScene(table[sceneName_].name);
	}

	ImGui::End();
#endif
}

void SceneManager::SetScene() {
	if (now_==next_) {
		return;
	}

	now_ = next_;
	sceneName_ = TranslateName(now_);
	scene_ = SceneFactory::CreateScene(now_);
	scene_->SetWindowWidth(windowWidth_);
	scene_->SetWindowHeight(windowHeight_);
	scene_->Initialize();
	EmpSystems::GetInstance()->RebindRenderTarget();
	ManagementLog::Log("Online");
}

int SceneManager::TranslateName(std::string str) {
	for (int i = 0; i < 4;i++) {
		if (table[i].name==str.c_str()) {
			return table[i].num;
		}
	}

	return 0;
}