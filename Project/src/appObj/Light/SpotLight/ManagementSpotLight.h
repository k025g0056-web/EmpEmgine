#pragma once
#include"SpotLight.h"
#include"DataModel/Vector3.h"
#include<d3d12.h>
#include<wrl.h>

class ManagementSpotLight{
	Microsoft::WRL::ComPtr<ID3D12Resource> spotLightResource_ = nullptr;
	SpotLight* spotLightData_ = nullptr;

	void InitialParam();
public:
	void Initialize(ID3D12Device* device);
	void DrawCall(ID3D12GraphicsCommandList* commandList);
	void GUI();
	void Release();

	Vector3 GetDirection() { return spotLightData_->position; }
};

