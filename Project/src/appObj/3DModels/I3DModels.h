#pragma once
#include<string>
#include"DataModel/TransForm3d.h"
#include"DataModel/Vector4.h"

class I3DModels{
	int model_;
	std::string name_;
	Transform3d transform_;
	Vector4 color;

	void GUI ();
	void InitialParam();

public:
	void Initialize(const int& model,const std::string& name);

	void Update();

	void Draw();

};

