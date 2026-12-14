#pragma once
#include"Scene/Base/SceneBase.h"
#include<memory>
#include<string>

class AbstractSceneFactory{


public:
	virtual ~AbstractSceneFactory() = default;
	virtual void Gui() = 0;
	virtual std::unique_ptr<Scene> CreateScene(const std::string& sceneName) = 0;
};

