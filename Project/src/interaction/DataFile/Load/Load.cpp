#include "Load.h"
#include<fstream>
#include <filesystem>
#include"Log/ManagementLog.h"

bool Loader::txt(float& param, const std::string& filepath, const std::string& id) {
	ManagementLog::Log("Load Start {}:{}", { filepath.c_str(), id.c_str() });

	std::filesystem::path path =
		std::filesystem::path("resources/dataLake") / (filepath + ".txt");

	// ファイルを開く
	std::ifstream input(path);

	if (!input.is_open()) {
		return false;
	}

	std::string line;

	while (std::getline(input, line)) {

		// IDを検索
		size_t pos = line.find(':');

		if (pos == std::string::npos) {
			continue;
		}

		// ID部分を取得
		std::string key = line.substr(0, pos);

		if (key != id) {
			continue;
		}

		// 数値部分を取得
		std::string value = line.substr(pos + 1);

		try {
			param = std::stof(value);
			ManagementLog::Log("Load succes {},{}", { filepath.c_str(), id.c_str() });
			return true;
		}catch (...) {
			return false;
		}
	}

	return false;
}

bool Loader::LoadValue(nlohmann::json& value,const std::string& filepath,const std::string& id) {
	ManagementLog::Log("Load Start {}:{}", { filepath.c_str(), id.c_str() });

	auto path = std::filesystem::path("resources/dataLake")
		/ (filepath + ".json");

	std::ifstream input(path);
	if (!input.is_open()) {
		return false;
	}

	try {
		nlohmann::json data;
		input >> data;

		auto key = nlohmann::json::json_pointer("/"+id);

		if (!data.contains(key)) {
			return false;
		}

		value = data.at(key);
		ManagementLog::Log("Load succes {}:{}", { filepath.c_str(), id.c_str() });

		return true;
	}
	catch (const nlohmann::json::exception&) {
		return false;
	}
}

bool Loader::json(float& param,const std::string& filepath,const std::string& id) {
	nlohmann::json value;

	if (!LoadValue(value, filepath, id) || !value.is_number()) {
		return false;
	}

	param = value.get<float>();
	return true;
}

bool Loader::json(Vector3& param, const std::string& filepath, const std::string& id) {
	nlohmann::json value;

	if (!LoadValue(value, filepath, id) || !value.is_object()) {
		return false;
	}

	try {
		float x = value.at("x").get<float>();
		float y = value.at("y").get<float>();
		float z = value.at("z").get<float>();

		param.x = x;
		param.y = y;
		param.z = z;

		return true;
	}
	catch (const nlohmann::json::exception&) {
		return false;
	}
}

bool Loader::json(Vector4& param, const std::string& filepath, const std::string& id) {
	nlohmann::json value;

	if (!LoadValue(value, filepath, id) || !value.is_object()) {
		return false;
	}

	try {
		float x = value.at("x").get<float>();
		float y = value.at("y").get<float>();
		float z = value.at("z").get<float>();
		float w = value.at("w").get<float>();

		param.x = x;
		param.y = y;
		param.z = z;
		param.w = w;

		return true;
	}
	catch (const nlohmann::json::exception&) {
		return false;
	}
}