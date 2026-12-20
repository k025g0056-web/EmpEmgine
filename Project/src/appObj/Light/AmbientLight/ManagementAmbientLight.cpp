#include "ManagementAmbientLight.h"
#include"externals/imgui/imgui.h"
#include"Internal/DX12Mechanics/DX12Mechanics.h"
#include"core/wrapper/EmpEngine.h"

void ManagementAmbientLight::Initialize(ID3D12Device* device) {
	ambientLightResource_ =
		DX12Mechanics::CreateBufferResource(device, sizeof(AmbientLight), 256);

	ambientLightResource_->Map(
		0, nullptr, reinterpret_cast<void**>(&ambientLightData_));

	InitialParam();
}

void ManagementAmbientLight::InitialParam() {
	if (!EmpEngine::Data().Load().json(ambientLightData_->color,"Light","AmbientLight/color")) {
		ambientLightData_->color = { 1.0f,1.0f,1.0f,1.0f };
	}

	if (!EmpEngine::Data().Load().json(ambientLightData_->intensity,"Light","AmbientLight/intensity")) {
		ambientLightData_->intensity = 1.0f;
	}

}

void ManagementAmbientLight::GUI() {
#ifdef USE_IMGUI
	ImGui::Begin("ambient Light");
	ImGui::Separator();
	ImGui::DragFloat4("color", &ambientLightData_->color.x, 0.01f, 0.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load Color")) {
		if (!EmpEngine::Data().Load().json(ambientLightData_->color, "Light", "AmbientLight/color")) {
			ambientLightData_->color = { 1, 1, 1, 1 };
		}
	}

	if (ImGui::Button("Save Color")) {
		EmpEngine::Data().Save().json(ambientLightData_->color, "Light", "AmbientLight/color");
	}

	
	ImGui::Separator();
	ImGui::DragFloat("intensity", &ambientLightData_->intensity, 0.01f, 0.0f, 1.0f, "%.3f", 0);
	if (ImGui::Button("Load intensity")) {
		if (!EmpEngine::Data().Load().json(ambientLightData_->intensity, "Light", "AmbientLight/intensity")) {
			ambientLightData_->intensity = 1.0f;
		}
	}

	if (ImGui::Button("Save intensity")) {
		EmpEngine::Data().Save().json(ambientLightData_->intensity, "Light", "AmbientLight/intensity");
	}

	ImGui::Separator();
	ImGui::End();
#endif // USE_IMGUI



}

void ManagementAmbientLight::DrawCall(ID3D12GraphicsCommandList* commandList) {
	commandList->SetGraphicsRootConstantBufferView(
		7, ambientLightResource_->GetGPUVirtualAddress());
}

void ManagementAmbientLight::Release() {
	if (ambientLightResource_) {
		ambientLightResource_.Reset();
		ambientLightResource_ = nullptr;
		ambientLightData_ = nullptr;
	}
}