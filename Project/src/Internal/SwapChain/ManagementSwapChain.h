#pragma once
#include <Windows.h>
#include <d3d12.h>
#include <dxgi1_6.h>
#include <wrl.h>
#include<cassert>
#include<array>
#include<cstdint>
#include<unordered_map>

struct SwapchainData{
	Microsoft::WRL::ComPtr<IDXGISwapChain4> swapChain_;
	std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> buffer = { nullptr };
};

class ManagementSwapChain {
	DXGI_SWAP_CHAIN_DESC1 swapChainDesc_{};
	std::unordered_map<uint32_t, SwapchainData> swapChains_;

public:
	void Initialize(int windowWidth,int windowHeight, ID3D12CommandQueue* comanndQueue,HWND hwnd, IDXGIFactory7* dxgiFactory);
	void Release();
	void ReleaseSwapChainBuffers();
	void Resize(UINT width, UINT height);
	void PullTheSwapChain();

	const std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2>& GetSwapChainResources(int i);
	IDXGISwapChain4* GetSwapChain(int i) const;
	Microsoft::WRL::ComPtr<IDXGISwapChain4>GetSwapChainComPtr(int i);
	DXGI_SWAP_CHAIN_DESC1 GetSwapChainDesc();
};