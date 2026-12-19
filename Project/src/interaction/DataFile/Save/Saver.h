#pragma once
#include<string>
#include"DataModel/Vector3.h"
class Saver{

public:
	void txt(const float& param, const std::string& filepath, const std::string& id);
	void json(const float& param, const std::string& filepath, const std::string& id);
	void json(const Vector3& param, const std::string& filepath, const std::string& id);
};

