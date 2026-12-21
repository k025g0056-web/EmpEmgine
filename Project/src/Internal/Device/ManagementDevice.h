#pragma once
#include<d3d12.h>
#include<dxgi1_6.h>
#include<wrl.h>

class ManagementDevice {
	Microsoft::WRL::ComPtr<ID3D12Device>device_;
public:
	void CreateDevice(IDXGIAdapter4* useAdaptor);
	ID3D12Device* GetDevice()const;
	void Release();
};