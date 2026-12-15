#pragma once
#include<string>
#include"DataModel/TransForm3d.h"

class I3DModels{
	int model_;
	std::string name_;
	Transform3d transform_;

	void Gui();

public:
	void Initialize(const int& model,const std::string& name);

	void Update();

	void Draw();

};

