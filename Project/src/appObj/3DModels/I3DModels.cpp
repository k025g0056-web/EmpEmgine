#include "I3DModels.h"
#include"core/wrapper/EmpEngine.h"
#include "externals/imgui/imgui.h"
#include"Scene/wrapper/SceneSystem.h"

void I3DModels::Initialize(const int& model, const std::string&name) {
	model_ = model;
	name_ = name;
	color = { 1.0f,1.0f,1.0f,1.0f };
}

void I3DModels::InitialParam() {
	if (!EmpEngine::Data().Load().json(transform_.translate,name_,"position")) {
		transform_.translate = { 0.0f,0.0f,0.0f };
	}

	if (!EmpEngine::Data().Load().json(transform_.rotate,name_,"rotate")) {
		transform_.rotate = { 0.0f,0.0f,0.0f };
	}

	if (!EmpEngine::Data().Load().json(transform_.scale,name_,"scale")) {
		transform_.scale = { 1.0f,1.0f,1.0f };
	}

	if (!EmpEngine::Data().Load().json(color,name_,"color")) {
		color = { 1.0f,1.0f,1.0f,1.0f };
	}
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

	ImGui::Separator();
	ImGui::DragFloat3("位置", &transform_.translate.x, 1.0f, -1000.0f, 1000.0f);
	if (ImGui::Button("Load position")) {
		if (!EmpEngine::Data().Load().json(transform_.translate, name_, "position")) {
			transform_.translate = { 0.0f,0.0f,0.0f };
		}
	}

	if (ImGui::Button("Save Position")) {
		EmpEngine::Data().Save().json(transform_.translate, name_, "position");
	}

	ImGui::Separator();
	ImGui::DragFloat3("大きさ", &transform_.scale.x, 1.0f, 0.1f, 1000.0f);
	if (ImGui::Button("Load scale")) {
		if (!EmpEngine::Data().Load().json(transform_.scale, name_, "scale")) {
			transform_.scale = { 1.0f,1.0f,1.0f };
		}
	}

	if (ImGui::Button("Save scale")) {
		EmpEngine::Data().Save().json(transform_.scale, name_, "scale");
	}

	ImGui::Separator();
	ImGui::DragFloat3("回転", &transform_.rotate.x, 1.0f, -1000.0f, 1000.0f);
	if (ImGui::Button("Load rotate")) {
		if (!EmpEngine::Data().Load().json(transform_.rotate, name_, "rotate")) {
			transform_.rotate = { 0.0f,0.0f,0.0f };
		}
	}

	if (ImGui::Button("Save rotate")) {
		EmpEngine::Data().Save().json(transform_.rotate, name_, "rotate");
	}

	if (ImGui::Button("カメラを見る")) {
		transform_.rotate = SceneSystem::GetCamera()->GetCameraRotate();
	}

	ImGui::Separator();
	ImGui::ColorEdit4("color", &color.x);
	if (ImGui::Button("Load color")) {
		if (!EmpEngine::Data().Load().json(color, name_, "color")) {
			color = { 1.0f,1.0f,1.0f,1.0f };
		}
	}

	if (ImGui::Button("Save color")) {
		EmpEngine::Data().Save().json(color, name_, "color");
	}

	ImGui::End();
#endif // USE_IMGUI

}