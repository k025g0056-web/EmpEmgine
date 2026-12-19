#include "ManagementPointLight.h"
#include"externals/imgui/imgui.h"
#include"Internal/DX12Mechanics/DX12Mechanics.h"

void ManagementPointLight::Initialize(ID3D12Device* device) {
	pointLightResource_ =
		DX12Mechanics::CreateBufferResource(device, sizeof(PointLight), 256);

	pointLightResource_->Map(
		0, nullptr, reinterpret_cast<void**>(&pointLightData_));

	pointLightData_->color = { 1, 1, 1, 1 };
	pointLightData_->position = { 0, 2, -2 };
	pointLightData_->intensity = 1.0f;
}

void ManagementPointLight::GUI() {
#ifdef USE_IMGUI
	ImGui::Begin("point Light");
	ImGui::SliderFloat4("color", &pointLightData_->color.x, 0.0f, 1.0f, "%.3f", 0);
	ImGui::SliderFloat3("position", &pointLightData_->position.x, -1000.0f, 1000.0f, "%.3f", 0);
	ImGui::SliderFloat("intensity", &pointLightData_->intensity, 0.0f, 1.0f, "%.3f", 0);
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