#pragma once
#include"core/internal/EmpSystems.h"
#include"DataModel/Vector4.h"

class EmpEngine {
public:
	static void SetWindowSize(unsigned int index, int windowWidth, int windowHeight);
	static void LightGUI();
	static LoaderManager& Resource();
	static DrawManager& Draw();
	static void SetWindowColor(Vector4 color);
	static void DrawLight();
	static int GetWhite1x1();
	static float DeltaTime();
	static std::mt19937& GetRandom();
	static Math GetMath();
	static DataFile Data();
	static Pipeline& GetPipeLine(const std::string& name);
};