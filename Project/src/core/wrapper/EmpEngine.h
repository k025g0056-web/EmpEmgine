#pragma once
#include"core/internal/EmpSystems.h"
#include"DataModel/Vector3.h"
#include"DataModel/Vector4.h"
#include"Scene/Manager/SceneManager.h"
#include"DataModel/ModelData.h"

class EmpEngine {
public:
	static void SetWindowSize(unsigned int index, int windowWidth, int windowHeight);
	static void LightGUI();
	static LoaderManager& Resource();
	static DrawManager& Draw();
	static void SetWindowColor(Vector4 color);
	static void DrawLight();
	// EmpEngine 経由で呼べるようにするなの
	static int GetWhite1x1();
	static void RebindRenderTarget();
	static float DeltaTime();
	static std::mt19937& GetRandom();
};