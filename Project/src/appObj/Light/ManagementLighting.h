#pragma once
#include"DataModel/DirectionalLight.h"
#include"DataModel/PointLight.h"
#include<d3d12.h>
#include<wrl.h>

class ManagementLighting {
	Microsoft::WRL::ComPtr<ID3D12Resource> directionalLightResource_=nullptr;
	DirectionalLight* directionalLightData=nullptr;

	Microsoft::WRL::ComPtr<ID3D12Resource> pointLightResource_ = nullptr;
	PointLight* pointLightData_ = nullptr;

public:
	void Initialize(ID3D12Device* device);
	void DrawCall(ID3D12GraphicsCommandList* commandList);
	void GUI();
	void Release();

	Vector3 GetDirection() { return directionalLightData->direction; }
};