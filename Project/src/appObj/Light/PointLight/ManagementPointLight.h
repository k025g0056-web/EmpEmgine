#pragma once
#include"PointLight.h"
#include"DataModel/Vector3.h"
#include<d3d12.h>
#include<wrl.h>

class ManagementPointLight{
	Microsoft::WRL::ComPtr<ID3D12Resource> pointLightResource_ = nullptr;
	PointLight* pointLightData_ = nullptr;

	void InitialParam();
public:
	void Initialize(ID3D12Device* device);
	void DrawCall(ID3D12GraphicsCommandList* commandList);
	void GUI();
	void Release();

	Vector3 GetDirection() { return pointLightData_->position; }


};

