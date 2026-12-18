#pragma once
#include<string>
class Saver{

public:
	void txt(const float& param, const std::string& filepath, const std::string& id);
	void json(const float& param, const std::string& filepath, const std::string& id);
};

