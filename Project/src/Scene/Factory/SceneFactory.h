#pragma once
#include"Scene/Abstract/AbstractSceneFactory.h"
#include<memory>
#include<string>
#include"DataModel/SceneTable.h"
#include<array>
class SceneFactory:public AbstractSceneFactory{

	int sceneName_ = 1;
	std::array<Scenetable, 4> table{ {
		{ "Title", 0 },
		{ "Play", 1 },
		{ "Clear", 2 },
		{ "Over", 3 }
	} };


public:
	void Gui()override;
	std::unique_ptr<Scene> CreateScene(const std::string& sceneName)override;
};

