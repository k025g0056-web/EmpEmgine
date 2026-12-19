#pragma once
#include"appObj/Camera/Camera3d/Camera3d.h"
#include<string>
class SceneSystem {
public:
	static void Set(const std::string& name);
	static void SetWidth(int width);
	static void SetHeight(int height);
	static Camera3d* GetCamera();
};
