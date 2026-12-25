#pragma once
#include<d3d12.h>
#include<dxgi1_6.h>
#include<wrl.h>
#include<cstdint>
#include<array>
#include<unordered_map>
#include<vector>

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
	std::unordered_map<uint32_t, std::array<D3D12_CPU_DESCRIPTOR_HANDLE, 2>>rtvHandlesById_;
	
	D3D12_CPU_DESCRIPTOR_HANDLE renderTextureRtvHandle_{};
	UINT srvDescriptorSize_ = 0;
	bool growUp_ = false;

	UINT rtvCapacity_ = 3;
	UINT nextRtvIndex_ = 0;
	std::unordered_map<uint32_t, UINT> rtvIndexById_;
	std::vector<UINT> freeRtvIndices_;

	void GenerateRenderTexture(ID3D12Device* device);
	void GenerateDescriptorHeap(ID3D12Device* device, Microsoft::WRL::ComPtr<ID3D12DescriptorHeap>& descriptorHeap,UINT heap, int view);
	void GenerateSrvDescriptorHeap(ID3D12Device* device);
	void GenerateDsvDescriptorHeap(ID3D12Device* device);
	void GenerateRTV(ID3D12Device* device,std::array<Microsoft::WRL::ComPtr<ID3D12Resource>,2> swapChainResorces,int id);
	void GenerateDsvDesc(ID3D12Device* device, ID3D12Resource* depthStencilResource);
public:
	void Initialize(ID3D12Device* device, ID3D12Resource* depthStencilResource, std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> swapChainResorces);
	static Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> CreateDescriptorHeap(ID3D12Device* device,
		D3D12_DESCRIPTOR_HEAP_TYPE heapType, UINT numDescriptors, bool shaderVisible);
	void Release();
	SrvSlot AllocateSrv(ID3D12Device* device);
	void UpdateDsv(ID3D12Device* device, ID3D12Resource* depthStencilResource);
	void RecreateRTV(ID3D12Device* device, std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> swapChainResorces,int id);
	void GrowSRVHeap(ID3D12Device* device);

	ID3D12DescriptorHeap* GetRtvDescriptorHeap()const;
	D3D12_DESCRIPTOR_HEAP_DESC GetRtvDescriptorHeapDesc() const;
	D3D12_RENDER_TARGET_VIEW_DESC GetRtvDesc()const;
	D3D12_CPU_DESCRIPTOR_HANDLE GetRtvStartHandle()const;
	D3D12_CPU_DESCRIPTOR_HANDLE GetRenderTextureRtvHandle() const;
	D3D12_CPU_DESCRIPTOR_HANDLE GetRenderTextureSrvHandleCPU() const;
	D3D12_GPU_DESCRIPTOR_HANDLE GetRenderTextureSrvHandleGPU() const;
	D3D12_CPU_DESCRIPTOR_HANDLE GetDsvHandle() const;
	ID3D12DescriptorHeap* GetSrvDescriptorHeap();
	ID3D12DescriptorHeap* GetDsvDescriptorHeap();
	D3D12_CPU_DESCRIPTOR_HANDLE GetCPUPtr(UINT index);
	D3D12_GPU_DESCRIPTOR_HANDLE GetGPUPtr(UINT index);
	std::array<D3D12_CPU_DESCRIPTOR_HANDLE, 2> GetRtvHandles(int id);
	bool GetGrowUp();

};