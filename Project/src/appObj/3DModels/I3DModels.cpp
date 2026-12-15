#include "I3DModels.h"
#include"core/wrapper/EmpEngine.h"
#include "externals/imgui/imgui.h"
#include"Scene/wrapper/SceneSystem.h"

void I3DModels::Initialize(const int& model, const std::string&name) {
	model_ = model;
	name_ = name;
	color = { 1.0f,1.0f,1.0f,1.0f };
}

void I3DModels::Update() {
	GUI();
}

void I3DModels::Draw() {
	EmpEngine::Draw().DrawModel<Model>(model_, transform_, color);
}

void I3DModels::GUI() {
#ifdef USE_IMGUI
	ImGui::Begin(name_.c_str());
	if (ImGui::DragFloat3("位置",&transform_.translate.x,1.0f,-1000.0f,1000.0f)) {

	}

	if (ImGui::DragFloat3("大きさ", &transform_.scale.x, 1.0f, -1000.0f, 1000.0f)) {

	}

	if (ImGui::DragFloat3("回転", &transform_.rotate.x, 1.0f, -1000.0f, 1000.0f)) {

	}

	if (ImGui::Button("カメラを見る")) {
		transform_.rotate = SceneSystem::GetCamera()->GetCameraRotate();
	}

	if (ImGui::ColorEdit4("color",&color.x)) {

	}

	ImGui::End();
#endif // USE_IMGUI

}