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

void SceneManager::Initialize(int windowWidth, int windowHeight, SceneName scene) {
	windowWidth_ = windowWidth;
	windowHeight_ = windowHeight;
	camera_->Initialize();
	BookingScene(scene);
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

void SceneManager::BookingScene(SceneName scene) {
	if (scene<SceneName::Max&&scene>=SceneName::Title) {
		next_ = scene;
	}
}

void SceneManager::Gui() {
#ifdef USE_IMGUI
	ImGui::Begin("SceneChange");

	if (ImGui::Combo("Scene", &sceneName_, table, 4)) {
		BookingScene(static_cast<SceneName>(sceneName_));
	}

	ImGui::End();
#endif
}

void SceneManager::SetScene() {
	if (now_==next_) {
		return;
	}

	now_ = next_;
	sceneName_ = static_cast<int>(now_);
	scene_ = SceneFactory::CrateScene(now_);
	scene_->SetWindowWidth(windowWidth_);
	scene_->SetWindowHeight(windowHeight_);
	scene_->Initialize();
	EmpSystems::GetInstance()->RebindRenderTarget();
	ManagementLog::Log("Online");
}