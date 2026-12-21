#pragma once
#include"Scene/Base/SceneBase.h"
#include<memory>
#include"appObj/Camera/Camera3d/Camera3d.h"
#include<string>
#include"Scene/Abstract/AbstractSceneFactory.h"

class SceneManager {
	std::unique_ptr<Scene> scene_;
	std::unique_ptr<Camera3d> camera_;
	std::string now_;
	std::string next_;
	int windowWidth_ = 0;
	int windowHeight_ = 0;
	
	std::unique_ptr<AbstractSceneFactory> scenefactory_ = nullptr;
public:
	
	static SceneManager* GetInstance();

	void Initialize(int windowWidth, int windowHeight,const std::string& sceneName);

	bool EndManagement();

	void Update();

	void Draw();

	void BookingScene(const std::string& sceneName);

	void SetScene();

	void SetWidth(int width);
	void SetHeight(int height);
	void SetSceneFactory(std::unique_ptr<AbstractSceneFactory> scenefactory);
	Camera3d* GetCamera();
private:
	SceneManager();
	~SceneManager() = default;
	SceneManager(const SceneManager&) = delete;
	SceneManager& operator=(const SceneManager&) = delete;
};
