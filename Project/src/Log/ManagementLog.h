#pragma once
#include<Windows.h>
#include<string>
#include<fstream>
#include<initializer_list>
#include<any>

class  ManagementLog{
	static std::string logPath_;
	static std::ofstream logOutPut_;
public:
	static void Initialize();
	static void Gui();
	static void Log(std::ofstream& os, const std::string& message);
	static void Log(const std::string& message);
	static void Log(std::string message,std::initializer_list<std::any>args);
	static void Log(const std::wstring& message);
	static std::string ConvertToUTF8(const std::wstring& wstr);
	static std::wstring ConvertString(const std::string& str);
};