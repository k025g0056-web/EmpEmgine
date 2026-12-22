#include "Saver.h"
#include<fstream>
#include <filesystem>
#include"Log/ManagementLog.h"

void Saver::txt(const float& param, const std::string& filepath, const std::string& id) {
	ManagementLog::Log("Save Start {}:{}", { filepath.c_str(), id.c_str() });
	std::filesystem::path path =
		std::filesystem::path("resources/dataLake") / (filepath + ".txt");

	//内容を保管するニダ
	std::vector<std::string> lines;
	std::ifstream input(path);
	std::string line;
	while (std::getline(input, line)) {
		lines.push_back(line);
	}

	//この会ではつかわないので閉じるニダ
	input.close();

	//IDの検査をするニダ
	bool find = false;
	for (auto it = lines.begin(); it != lines.end();) {
		const std::size_t separator = it->find(":");
		if (separator == std::string::npos) {
			++it;
			continue;//区切りがないなら無視するニダ
		}

		const std::string saveId = it->substr(0, separator);

		if (saveId == id) {
			if (!find) {
				*it = id + ":" + std::to_string(param);
				find = true;
				++it;
			}
			else {
				//2つ目以降は消すニダ
				it = lines.erase(it);
			}
		}
		else {
			++it;
		}
	}

	if (!find) {
		lines.push_back(id + ":" + std::to_string(param));
	}

	std::ofstream output(path, std::ios::trunc);

	if (!output.is_open()) {
		return;
	}

	for (const std::string& save : lines) {
		output << save << '\n';
	}

	ManagementLog::Log("Save succes {}:{}", { filepath.c_str(), id.c_str() });
}

void Saver::SaveValue(const nlohmann::json& value,
	const std::string& filepath,
	const std::string& id) {
	ManagementLog::Log("Save Start {}:{}", { filepath.c_str(), id.c_str() });

	try {
		auto path = std::filesystem::path("resources/dataLake")
			/ (filepath + ".json");

		nlohmann::json data = nlohmann::json::object();

		if (std::filesystem::exists(path)) {
			std::ifstream input(path);
			if (!input.is_open()) {
				return;
			}

			input >> data;

			if (!data.is_object()) {
				return;
			}
		}

		data[nlohmann::json::json_pointer("/" + id)] = value;

		// 文字列化に成功してからファイルを開く
		const std::string text = data.dump(4);

		std::ofstream file(path);
		if (!file.is_open()) {
			return;
		}

		file << text;
		ManagementLog::Log("Save succes {}:{}", { filepath.c_str(), id.c_str() });
	}
	catch (const nlohmann::json::exception&) {
		return;
	}
	catch (const std::filesystem::filesystem_error&) {
		return;
	}
}
void Saver::json(const float& param, const std::string& filepath, const std::string& id) {
	SaveValue(param, filepath, id);
}

void Saver::json(const Vector3& param, const std::string& filepath, const std::string& id) {
	nlohmann::json value = {
	  { "x", param.x },
	  { "y", param.y },
	  { "z", param.z }
	};

	SaveValue(value, filepath, id);
}

void Saver::json(const Vector4& param, const std::string& filepath, const std::string& id) {
	nlohmann::json value = {
	  { "x", param.x },
	  { "y", param.y },
	  { "z", param.z },
	  { "w", param.w },
	};

	SaveValue(value, filepath, id);
}