#pragma once
#pragma once
#include"Scene/Base/SceneBase.h"
#include<memory>
#include"appObj/Camera/Camera3d/Camera3d.h"

enum class SceneName {
	Title,
	Play,
	Clear,
	over,
	Max
};

class SceneManager {
	std::unique_ptr<Scene> scene_;
	SceneName now_ = SceneName::Title;
	SceneName next_ = SceneName::Max;
	std::unique_ptr<Camera3d> camera_;
	int sceneName_ = 1;
	const char* table[4]{
		"title",
		"play",
		"Clear",
		"over"
	};

	void Gui();

	int windowWidth_ = 0;
	int windowHeight_ = 0;
	


	SceneManager();
	~SceneManager() = default;
public:
	
	static SceneManager* GetInstance();

	void Initialize(int windowWidth, int windowHeight,SceneName scene);


	bool EndManagement();

	void Update();

	void Draw();

	void BookingScene(SceneName scene);

	void SetScene();

	SceneManager(const SceneManager&) = delete;
	SceneManager& operator=(const SceneManager&) = delete;
	void SetWidth(int width) { windowWidth_ = width; }
	void SetHeight(int height) { windowHeight_ = height; }

	Camera3d* GetCamera() { return camera_.get(); }
};
