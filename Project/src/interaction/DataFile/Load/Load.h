#pragma once
#include<string>
#include"DataModel/Vector3.h"
class Loader{

public:
	bool txt(float& param, const std::string& filepath, const std::string& id);
	bool json(float& param, const std::string& filepath, const std::string& id);
	bool json(Vector3& param, const std::string& filepath, const std::string& id);
};

