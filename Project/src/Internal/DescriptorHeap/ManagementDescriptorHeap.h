#pragma once
#include<d3d12.h>
#include<dxgi1_6.h>
#include<wrl.h>
#include<cstdint>
#include<array>

struct SrvSlot{
	UINT index;
	D3D12_CPU_DESCRIPTOR_HANDLE cpu;
	D3D12_GPU_DESCRIPTOR_HANDLE gpu;
};

enum {
	RTV = 0,
	SRV,
	DSV
};

class ManagementDescriptorHeap {
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> rtvDescriptorHeap_;
	D3D12_DESCRIPTOR_HEAP_DESC rtvDescriptorHeapDesc_{};
	D3D12_RENDER_TARGET_VIEW_DESC rtvDesc_{};
	D3D12_CPU_DESCRIPTOR_HANDLE rtvStartHandle_;
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> srvDescriptorHeap_;
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> dsvDescriptorHeap_;
	D3D12_DEPTH_STENCIL_VIEW_DESC dsvDesc_{};
	UINT capacity = 128;
	UINT nowHeap_ = 1;//0番はImGuiように開けましょう
	//RTVを二つ作るのでディスクリプタを二つ用意
	std::array<D3D12_CPU_DESCRIPTOR_HANDLE,2> rtvHandles_{};
	D3D12_CPU_DESCRIPTOR_HANDLE renderTextureRtvHandle_{};
	UINT srvDescriptorSize_ = 0;
	bool growUp_ = false;

	void GenerateDescriptorHeap(ID3D12Device* device, Microsoft::WRL::ComPtr<ID3D12DescriptorHeap>& descriptorHeap,UINT heap, int view);
	void GenerateSrvDescriptorHeap(ID3D12Device* device);
	void GenerateDsvDescriptorHeap(ID3D12Device* device);
	void GenerateRTV(ID3D12Device* device,std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,2> swapChainResorces);
	void GenerateDsvDesc(ID3D12Device* device, ID3D12Resource* depthStencilResource);
public:
	void Initialize(ID3D12Device* device, ID3D12Resource* depthStencilResource, std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> swapChainResorces);
	static Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> CreateDescriptorHeap(ID3D12Device* device,
		D3D12_DESCRIPTOR_HEAP_TYPE heapType, UINT numDescriptors, bool shaderVisible);

	ID3D12DescriptorHeap* GetRtvDescriptorHeap()const { return rtvDescriptorHeap_.Get(); }
	D3D12_DESCRIPTOR_HEAP_DESC GetRtvDescriptorHeapDesc() const { return rtvDescriptorHeapDesc_; }
	D3D12_RENDER_TARGET_VIEW_DESC GetRtvDesc()const { return rtvDesc_; }
	D3D12_CPU_DESCRIPTOR_HANDLE GetRtvStartHandle()const { return rtvStartHandle_; }
	D3D12_CPU_DESCRIPTOR_HANDLE GetRenderTextureRtvHandle() const { return renderTextureRtvHandle_; }
	D3D12_CPU_DESCRIPTOR_HANDLE GetRenderTextureSrvHandleCPU() const;
	D3D12_GPU_DESCRIPTOR_HANDLE GetRenderTextureSrvHandleGPU() const;
	D3D12_CPU_DESCRIPTOR_HANDLE GetDsvHandle() const;
	ID3D12DescriptorHeap* GetSrvDescriptorHeap() { return srvDescriptorHeap_.Get(); }
	ID3D12DescriptorHeap* GetDsvDescriptorHeap() { return dsvDescriptorHeap_.Get(); }
	void Release();
	SrvSlot AllocateSrv(ID3D12Device* device);
	void UpdateDsv(ID3D12Device* device, ID3D12Resource* depthStencilResource);
	D3D12_CPU_DESCRIPTOR_HANDLE GetCPUPtr(UINT index);
	D3D12_GPU_DESCRIPTOR_HANDLE GetGPUPtr(UINT index);
	std::array<D3D12_CPU_DESCRIPTOR_HANDLE, 2> GetRtvHandles() { return rtvHandles_; }
	void RecreateRTV(ID3D12Device* device, std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> swapChainResorces);
	bool GetGrowUp();
	void GrowSRVHeap(ID3D12Device* device);
};