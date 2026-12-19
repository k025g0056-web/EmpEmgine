#pragma once
#include<string>
#include"DataModel/Vector3.h"
#include "externals/json/json.hpp"
#include"DataModel/Vector4.h"

class Loader{
	bool LoadValue(nlohmann::json& value, const std::string& filepath, const std::string& id);
public:
	bool txt(float& param, const std::string& filepath, const std::string& id);
	bool json(float& param, const std::string& filepath, const std::string& id);
	bool json(Vector3& param, const std::string& filepath, const std::string& id);
	bool json(Vector4& param, const std::string& filepath, const std::string& id);
};

