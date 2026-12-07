#include "SceneManager.h"
#include"interaction/Input/Input.h"
#include"Scene/Game/Game.h"
#include"Scene/Title/Title.h"
#include"Scene/Clear/Clear.h"
#include"Scene/Over/Over.h"
#include"Scene/wrapper/SceneSystem.h"
#include"externals/imgui/imgui.h"
#include"Log/ManagementLog.h"
#include "core/wrapper/EmpEngine.h"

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
	SceneSystem::GetCamera()->Update(windowWidth_, windowHeight_);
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
	switch (now_) {
	case SceneName::Title:
		scene_ = std::make_unique<Title>();
		ManagementLog::Log("Title");
		break;
	case SceneName::Play:
		scene_ = std::make_unique<GameManager>();
		ManagementLog::Log("play");
		break;
	case SceneName::Clear:
		scene_ = std::make_unique<Clear>();
		ManagementLog::Log("clear");
		break;
	case SceneName::over:
		scene_ = std::make_unique<Over>();
		ManagementLog::Log("over");
		break;
	default:
		break;
	}

	scene_->SetWindowWidth(windowWidth_);
	scene_->SetWindowHeight(windowHeight_);
	scene_->Initialize();
	EmpEngine::RebindRenderTarget();
	ManagementLog::Log("Online");
}