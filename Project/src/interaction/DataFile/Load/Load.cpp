#include "Load.h"
#include<fstream>
#include <filesystem>

bool Loader::txt(float& param, const std::string& filepath, const std::string& id) {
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
			return true;
		}catch (...) {
			return false;
		}
	}

	return false;
}

