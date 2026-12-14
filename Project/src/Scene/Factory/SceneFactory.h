#pragma once
#include"Scene/Base/SceneBase.h"
#include<memory>
#include"DataModel/SceneName.h"
class SceneFactory{


public:

	static std::unique_ptr<Scene> CrateScene(SceneName scene);
};

