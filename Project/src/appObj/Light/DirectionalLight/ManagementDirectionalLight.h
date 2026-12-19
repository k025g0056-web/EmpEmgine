#pragma once
#include"DirectionalLight.h"
#include<d3d12.h>
#include<wrl.h>

class ManagementDirectionalLight{
	Microsoft::WRL::ComPtr<ID3D12Resource> directionalLightResource_ = nullptr;
	DirectionalLight* directionalLightData_ = nullptr;
	void InitialParam();
public:
	void Initialize(ID3D12Device* device);
	void DrawCall(ID3D12GraphicsCommandList* commandList);
	void GUI();
	void Release();

	Vector3 GetDirection() { return directionalLightData_->direction; }

};

