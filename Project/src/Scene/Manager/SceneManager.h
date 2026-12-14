#pragma once
#pragma once
#include"Scene/Base/SceneBase.h"
#include<memory>
#include"appObj/Camera/Camera3d/Camera3d.h"
#include<string>

class SceneManager {
	struct Scenetable {
		const char* name;
		int num;
	};
	std::unique_ptr<Scene> scene_;
	std::unique_ptr<Camera3d> camera_;
	std::string now_;
	std::string next_;
	int sceneName_ = 1;
	std::array<Scenetable, 4> table{ {
		{ "Title", 0 },
		{ "Play", 1 },
		{ "Clear", 2 },
		{ "Over", 3 }
	} };

	void Gui();

	int windowWidth_ = 0;
	int windowHeight_ = 0;
	


	SceneManager();
	~SceneManager() = default;
	int TranslateName(std::string str);
public:
	
	static SceneManager* GetInstance();

	void Initialize(int windowWidth, int windowHeight,const std::string& sceneName);


	bool EndManagement();

	void Update();

	void Draw();

	void BookingScene(const std::string& sceneName);

	void SetScene();

	SceneManager(const SceneManager&) = delete;
	SceneManager& operator=(const SceneManager&) = delete;
	void SetWidth(int width) { windowWidth_ = width; }
	void SetHeight(int height) { windowHeight_ = height; }

	Camera3d* GetCamera() { return camera_.get(); }
};
