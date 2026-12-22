#include "SceneManager.h"
#include"interaction/Input/Input.h"
#include"Log/ManagementLog.h"
#include"core/internal/EmpSystems.h"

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
	scenefactory_->Gui();
#endif
	scene_->Update();
	camera_->Update(windowWidth_, windowHeight_);
}

void SceneManager::Draw() {
	scene_->Draw();
	ManagementLog::Gui();
}

bool SceneManager::EndManagement() {
	// ESCキーが押されたらループを抜ける
	return (Input::GetInstance()->GetKeyBoard()->IsReleaseVk(MDK_ESCAPE));
}

void SceneManager::BookingScene(const std::string& sceneName) {
	next_ = sceneName;
}

void SceneManager::SetScene() {
	if (now_==next_) {
		return;
	}

	now_ = next_;
	scene_ = scenefactory_->CreateScene(now_);
	assert(scene_ && "sceneないんご");
	scene_->SetWindowWidth(windowWidth_);
	scene_->SetWindowHeight(windowHeight_);
	scene_->Initialize();
	EmpSystems::GetInstance()->RebindRenderTarget();
	ManagementLog::Log("Online\n");
}

void SceneManager::SetWidth(int width) { 
	windowWidth_ = width;
}

void SceneManager::SetHeight(int height) {
	windowHeight_ = height; 
}

void SceneManager::SetSceneFactory(std::unique_ptr<AbstractSceneFactory> scenefactory) { 
	scenefactory_ = std::move(scenefactory);
}

Camera3d* SceneManager::GetCamera() { 
	return camera_.get();
}
