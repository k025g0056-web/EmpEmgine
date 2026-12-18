#pragma once
#include<string>
class Loader{

public:
	bool txt(float& param, const std::string& filepath, const std::string& id);
	bool json(float& param, const std::string& filepath, const std::string& id);
};

