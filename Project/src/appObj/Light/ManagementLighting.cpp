#include"ManagementLighting.h"

void ManagementLighting::Initialize(ID3D12Device* device) {
	ambientLight_ = std::make_unique<ManagementAmbientLight>();
	direcionalLight_ = std::make_unique<ManagementDirectionalLight>();
	pointLight_ = std::make_unique<ManagementPointLight>();
	spotLight_ = std::make_unique<ManagementSpotLight>();

	ambientLight_->Initialize(device);
	direcionalLight_->Initialize(device);
	pointLight_->Initialize(device);
	spotLight_->Initialize(device);
}

void ManagementLighting::GUI() {
#ifdef USE_IMGUI
	ambientLight_->GUI();
	direcionalLight_->GUI();
	pointLight_->GUI();
	spotLight_->GUI();
#endif // USE_IMGUI

}

void ManagementLighting::DrawCall(ID3D12GraphicsCommandList* commandList) {
	ambientLight_->DrawCall(commandList);
	direcionalLight_->DrawCall(commandList);
	pointLight_->DrawCall(commandList);
	spotLight_->DrawCall(commandList);
}

void ManagementLighting::Release() {
	ambientLight_->Release();
	direcionalLight_->Release();
	pointLight_->Release();
	spotLight_->Release();
}

ManagementAmbientLight* ManagementLighting::GetAmbientLight() {
	return ambientLight_.get();
}

ManagementDirectionalLight* ManagementLighting::GetDirectionalLight() { 
	return direcionalLight_.get(); 
}

ManagementPointLight* ManagementLighting::GetPointLight() { 
	return pointLight_.get(); 
}

ManagementSpotLight* ManagementLighting::GetSpotLight() {
	return spotLight_.get();
}