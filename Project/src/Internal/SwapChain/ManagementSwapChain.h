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
	DXGI_SWAP_CHAIN_DESC1 desc_{};
};

class ManagementSwapChain {
	std::unordered_map<uint32_t, SwapchainData> swapChains_;

	void GenerateDesc(int windowWidth, int windowHeight,DXGI_SWAP_CHAIN_DESC1& desc);
public:
	void Initialize(int windowWidth,int windowHeight, ID3D12CommandQueue* comanndQueue,HWND hwnd, IDXGIFactory7* dxgiFactory);
	void Resize(UINT width, UINT height,int id);
	void PullTheSwapChain(int id);
	void GenerateSwapChain(int windowWidth, int windowHeight, ID3D12CommandQueue* comanndQueue, HWND hwnd, IDXGIFactory7* dxgiFactory, int id);

	void Release();
	void ReleaseSwapChainBuffers();
	void ReleaseSwapChain();
	void ReleaseSwapChainBuffer(int id);

	std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2>& GetSwapChainResources(int id);
	IDXGISwapChain4* GetSwapChain(int id) const;
	Microsoft::WRL::ComPtr<IDXGISwapChain4>GetSwapChainComPtr(int id);
	DXGI_SWAP_CHAIN_DESC1& GetSwapChainDesc(int id);
};