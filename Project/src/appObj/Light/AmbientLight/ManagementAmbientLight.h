#pragma once
#include"AmbientLight.h"
#include"DataModel/Vector3.h"
#include<d3d12.h>
#include<wrl.h>

class ManagementAmbientLight{
	Microsoft::WRL::ComPtr<ID3D12Resource> ambientLightResource_ = nullptr;
	AmbientLight* ambientLightData_ = nullptr;

	void InitialParam();
public:
	void Initialize(ID3D12Device* device);
	void DrawCall(ID3D12GraphicsCommandList* commandList);
	void GUI();
	void Release();

};

