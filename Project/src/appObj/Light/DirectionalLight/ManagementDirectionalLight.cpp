#include "ManagementDirectionalLight.h"
#include"externals/imgui/imgui.h"
#include"Internal/DX12Mechanics/DX12Mechanics.h"
#include"core/wrapper/EmpEngine.h"

void ManagementDirectionalLight::Initialize(ID3D12Device* device) {
	directionalLightResource_ = DX12Mechanics::CreateBufferResource(device, sizeof(DirectionalLight), 256);
	directionalLightResource_->Map(0, nullptr, reinterpret_cast<void**>(&directionalLightData_));
	InitialParam();
}

void ManagementDirectionalLight::InitialParam() {
	if (!EmpEngine::Data().Load().json(directionalLightData_->color, "Light", "DirectionalLight/color")) {
		directionalLightData_->color = { 1.0f,1.0f, 1.0f, 1.0f };
	}

	if (!EmpEngine::Data().Load().json(directionalLightData_->direction, "Light", "DirectionalLight/position")) {
		directionalLightData_->direction = { 0.0f,-1.0f,0.0f };
	}

	if (!EmpEngine::Data().Load().json(directionalLightData_->intensity, "Light", "DirectionalLight/intensity")) {
		directionalLightData_->intensity = 1.0f;
	}
}

void ManagementDirectionalLight::GUI() {
#ifdef USE_IMGUI
	ImGui::Begin("Directional Light");

	ImGui::Separator();
	ImGui::SliderFloat4("color", &directionalLightData_->color.x, 0.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load Color")) {
		if (!EmpEngine::Data().Load().json(directionalLightData_->color, "Light", "DirectionalLight/color")) {
			directionalLightData_->color = { 1, 1, 1, 1 };
		}
	}

	if (ImGui::Button("Save Color")) {
		EmpEngine::Data().Save().json(directionalLightData_->color, "Light", "DirectionalLight/color");
	}

	ImGui::Separator();
	ImGui::DragFloat3("direction", &directionalLightData_->direction.x,0.01f ,-1.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load direction")) {
		if (!EmpEngine::Data().Load().json(directionalLightData_->direction, "Light", "DirectionalLight/position")) {
			directionalLightData_->direction = { 0.0f,-1.0f,0.0f };
		}
	}

	if (ImGui::Button("Save direction")) {
		EmpEngine::Data().Save().json(directionalLightData_->direction, "Light", "DirectionalLight/position");
	}

	ImGui::Separator();
	ImGui::SliderFloat("intensity", &directionalLightData_->intensity, 0.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load intensity")) {
		if (!EmpEngine::Data().Load().json(directionalLightData_->intensity, "Light", "DirectionalLight/intensity")) {
			directionalLightData_->intensity = 1.0f;
		}
	}

	if (ImGui::Button("Save intensity")) {
		EmpEngine::Data().Save().json(directionalLightData_->intensity, "Light", "DirectionalLight/intensity");
	}


	ImGui::Separator();
	ImGui::End();
#endif // USE_IMGUI

}

void ManagementDirectionalLight::DrawCall(ID3D12GraphicsCommandList* commandList) {
	commandList->SetGraphicsRootConstantBufferView(
		3, directionalLightResource_->GetGPUVirtualAddress());
}

void ManagementDirectionalLight::Release() {
	if (directionalLightResource_) {
		directionalLightResource_.Reset();
		directionalLightResource_ = nullptr;
		directionalLightData_ = nullptr;
	}
}

Vector3 ManagementDirectionalLight::GetDirection() { 
	return directionalLightData_->direction;
}