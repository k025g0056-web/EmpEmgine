#pragma once
#include<Windows.h>
#include<d3d12.h>
#include<dxgi1_6.h>
#include <wrl.h>

class ManagementDXGIFactory {
	Microsoft::WRL::ComPtr<IDXGIFactory7> dxgiFactory_;
	Microsoft::WRL::ComPtr<IDXGIAdapter4>  useAdapter_;
public:
	void Initialize();
	void DecideAdapter();

	IDXGIFactory7* GetDXGIFactory() const;
	IDXGIAdapter4* GetUseAdapter() const;

	void Release();
};