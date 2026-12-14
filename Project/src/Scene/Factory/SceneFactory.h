#pragma once
#include"Scene/Base/SceneBase.h"
#include<memory>
class SceneFactory{


public:

	static std::unique_ptr<Scene> CreateScene(const std::string& sceneName);
};

