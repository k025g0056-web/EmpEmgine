#include"EmpEngine.h"
#include"Scene/Manager/SceneManager.h"


void EmpEngine::SetWindowSize(unsigned int index,int windowWidth,int windowHeight) {
	EmpSystems::GetInstance()->SetWindowSize(index, windowWidth, windowHeight);
	SceneManager::GetInstance()->SetWidth(windowWidth);
	SceneManager::GetInstance()->SetHeight(windowHeight);
}
void EmpEngine::LightGUI() {
	EmpSystems::GetInstance()->LightGUI();
}

void EmpEngine::SetWindowColor(Vector4 color) {
	EmpSystems::GetInstance()->SetWindowColor(color);
}

LoaderManager& EmpEngine::Resource() {
	return EmpSystems::GetInstance()->Resource();
}

DrawManager& EmpEngine::Draw() {
	return EmpSystems::GetInstance()->Draw();
}

void EmpEngine::DrawLight() {
	EmpSystems::GetInstance()->DrawLight();
}

int EmpEngine::GetWhite1x1() {
	return EmpSystems::GetInstance()->GetWhite1x1();
}

float EmpEngine::DeltaTime() {
	return EmpSystems::GetInstance()->DeltaTime();
}

std::mt19937& EmpEngine::GetRandom() {
	return EmpSystems::GetInstance()->GetRandom();
}

Math EmpEngine::GetMath() {
	return EmpSystems::GetInstance()->GetMath();
}

DataFile EmpEngine::Data() {
	return EmpSystems::GetInstance()->Data();
}

Pipeline& EmpEngine::GetPipeLine(const std::string& name) {
	return EmpSystems::GetInstance()->GetPipeLine(name);
}