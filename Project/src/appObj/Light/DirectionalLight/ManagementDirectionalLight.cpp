#include "ManagementDirectionalLight.h"
#include"externals/imgui/imgui.h"
#include"Internal/DX12Mechanics/DX12Mechanics.h"

void ManagementDirectionalLight::Initialize(ID3D12Device* device) {
	directionalLightResource_ = DX12Mechanics::CreateBufferResource(device, sizeof(DirectionalLight), 256);
	directionalLightResource_->Map(0, nullptr, reinterpret_cast<void**>(&directionalLightData_));
	directionalLightData_->color = { 1.0f,1.0f,1.0f,1.0f };
	directionalLightData_->direction = { 0.0f,-1.0f,0.0f };
	directionalLightData_->intensity = 1.0f;
}

void ManagementDirectionalLight::GUI() {
#ifdef USE_IMGUI
	ImGui::Begin("Directional Light");
	ImGui::SliderFloat4("color", &directionalLightData_->color.x, 0.0f, 1.0f, "%.3f", 0);
	ImGui::SliderFloat3("direction", &directionalLightData_->direction.x, -1.0f, 1.0f, "%.3f", 0);
	ImGui::SliderFloat("intensity", &directionalLightData_->intensity, 0.0f, 1.0f, "%.3f", 0);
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