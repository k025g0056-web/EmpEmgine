#include"ManagementLighting.h"

void ManagementLighting::Initialize(ID3D12Device* device) {
	direcionalLight_ = std::make_unique<ManagementDirectionalLight>();
	pointLight_ = std::make_unique<ManagementPointLight>();
	spotLight_ = std::make_unique<ManagementSpotLight>();

	direcionalLight_->Initialize(device);
	pointLight_->Initialize(device);
	spotLight_->Initialize(device);
}

void ManagementLighting::GUI() {
#ifdef USE_IMGUI
	direcionalLight_->GUI();
	pointLight_->GUI();
	spotLight_->GUI();
#endif // USE_IMGUI

}

void ManagementLighting::DrawCall(ID3D12GraphicsCommandList* commandList) {
	direcionalLight_->DrawCall(commandList);
	pointLight_->DrawCall(commandList);
	spotLight_->DrawCall(commandList);
}

void ManagementLighting::Release() {
	direcionalLight_->Release();
	pointLight_->Release();
	spotLight_->Release();
}