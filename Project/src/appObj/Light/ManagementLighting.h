#pragma once
#include"DirectionalLight/ManagementDirectionalLight.h"
#include"PointLight/ManagementPointLight.h"
#include"SpotLight/ManagementSpotLight.h"
#include"AmbientLight/ManagementAmbientLight.h"
#include<d3d12.h>
#include<memory>

class ManagementLighting {
	std::unique_ptr<ManagementAmbientLight> ambientLight_;
	std::unique_ptr<ManagementDirectionalLight> direcionalLight_;
	std::unique_ptr<ManagementPointLight> pointLight_;
	std::unique_ptr<ManagementSpotLight> spotLight_;

public:
	void Initialize(ID3D12Device* device);
	void DrawCall(ID3D12GraphicsCommandList* commandList);
	void GUI();
	void Release();

	ManagementDirectionalLight* GetDirectionalLight() { return direcionalLight_.get(); }
	ManagementPointLight* GetPointLight() { return pointLight_.get(); }
};