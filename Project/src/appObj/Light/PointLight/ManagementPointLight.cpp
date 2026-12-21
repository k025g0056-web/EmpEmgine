#include "ManagementPointLight.h"
#include"externals/imgui/imgui.h"
#include"Internal/DX12Mechanics/DX12Mechanics.h"
#include"core/wrapper/EmpEngine.h"

void ManagementPointLight::Initialize(ID3D12Device* device) {
	pointLightResource_ =
		DX12Mechanics::CreateBufferResource(device, sizeof(PointLight), 256);

	pointLightResource_->Map(
		0, nullptr, reinterpret_cast<void**>(&pointLightData_));
	InitialParam();
}

void ManagementPointLight::InitialParam() {
	if (!EmpEngine::Data().Load().json(pointLightData_->color,"Light","PointLight/color")) {
		pointLightData_->color = { 1, 1, 1, 1 };
	}

	if (!EmpEngine::Data().Load().json(pointLightData_->position,"Light","PointLight/position")) {
		pointLightData_->position = { 0, 2, -2 };
	}

	if (!EmpEngine::Data().Load().json(pointLightData_->intensity,"Light","PointLight/intensity")) {
		pointLightData_->intensity = 1.0f;
	}

	if (!EmpEngine::Data().Load().json(pointLightData_->radius,"Light","PointLight/radius")) {
		pointLightData_->radius = 4.0f;
	}

	if (!EmpEngine::Data().Load().json(pointLightData_->decay, "Light", "PointLight/decay")) {
		pointLightData_->decay = 0.0f;
	}
}

void ManagementPointLight::GUI() {
#ifdef USE_IMGUI
	ImGui::Begin("point Light");
	ImGui::Separator();
	ImGui::DragFloat4("color", &pointLightData_->color.x, 0.01f,0.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load Color")) {
		if (!EmpEngine::Data().Load().json(pointLightData_->color, "Light", "PointLight/color")) {
			pointLightData_->color = { 1, 1, 1, 1 };
		}
	}

	if (ImGui::Button("Save Color")) {
		EmpEngine::Data().Save().json(pointLightData_->color, "Light", "PointLight/color");
	}

	ImGui::Separator();
	ImGui::DragFloat3("position", &pointLightData_->position.x,0.01f, -1000.0f, 1000.0f, "%.3f", 0);
	if (ImGui::Button("Load position")) {
		if (!EmpEngine::Data().Load().json(pointLightData_->position, "Light", "PointLight/position")) {
			pointLightData_->position = { 0, 2, -2 };
		}
	}

	if (ImGui::Button("Save position")) {
		EmpEngine::Data().Save().json(pointLightData_->position, "Light", "PointLight/position");
	}

	ImGui::Separator();
	ImGui::DragFloat("intensity", &pointLightData_->intensity, 0.01f,0.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load intensity")) {
		if (!EmpEngine::Data().Load().json(pointLightData_->intensity, "Light", "PointLight/intensity")) {
			pointLightData_->intensity = 1.0f;
		}
	}

	if (ImGui::Button("Save intensity")) {
		EmpEngine::Data().Save().json(pointLightData_->intensity, "Light", "PointLight/intensity");
	}

	ImGui::Separator();
	ImGui::DragFloat("radius", &pointLightData_->radius, 0.01f, 0.0f, 100.0f, "%.3f", 0);
	if (ImGui::Button("Load radius")) {
		if (!EmpEngine::Data().Load().json(pointLightData_->radius, "Light", "PointLight/radius")) {
			pointLightData_->radius = 4.0f;
		}
	}

	if (ImGui::Button("Save radius")) {
		EmpEngine::Data().Save().json(pointLightData_->radius, "Light", "PointLight/radius");
	}

	ImGui::Separator();
	ImGui::DragFloat("decay", &pointLightData_->decay, 0.01f, 0.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load decay")) {
		if (!EmpEngine::Data().Load().json(pointLightData_->decay, "Light", "PointLight/decay")) {
			pointLightData_->decay = 0.0f;
		}
	}

	if (ImGui::Button("Save decay")) {
		EmpEngine::Data().Save().json(pointLightData_->decay, "Light", "PointLight/decay");
	}

	ImGui::Separator();
	ImGui::End();
#endif // USE_IMGUI

}

void ManagementPointLight::DrawCall(ID3D12GraphicsCommandList* commandList) {
	commandList->SetGraphicsRootConstantBufferView(
		5, pointLightResource_->GetGPUVirtualAddress());
}

void ManagementPointLight::Release() {
	if (pointLightResource_) {
		pointLightResource_.Reset();
		pointLightResource_ = nullptr;
		pointLightData_ = nullptr;
	}
}

Vector3 ManagementPointLight::GetDirection() { 
	return pointLightData_->position; 
}