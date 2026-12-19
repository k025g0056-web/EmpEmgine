#pragma once
#include"DirectionalLight/ManagementDirectionalLight.h"
#include"PointLight/ManagementPointLight.h"
#include<d3d12.h>
#include<wrl.h>

class ManagementLighting {
	
	Microsoft::WRL::ComPtr<ManagementDirectionalLight>direcionalLight_;
	Microsoft::WRL::ComPtr<ManagementPointLight> pointLight_;

public:
	void Initialize(ID3D12Device* device);
	void DrawCall(ID3D12GraphicsCommandList* commandList);
	void GUI();
	void Release();

	ManagementDirectionalLight* GetDirectionalLight() { return direcionalLight_.Get(); }
	ManagementPointLight* GetPointLight() { return pointLight_.Get(); }
};