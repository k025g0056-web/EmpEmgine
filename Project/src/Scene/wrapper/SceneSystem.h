#pragma once
#include"appObj/Camera/Camera3d/Camera3d.h"
#include<string>
class SceneSystem {
public:
	static void Set(const std::string& name);
	static Camera3d* GetCamera();
};
