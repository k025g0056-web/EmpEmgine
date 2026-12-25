#include"ManagementDescriptorHeap.h"
#pragma comment(lib,"d3d12.lib")
#pragma comment(lib,"dxgi.lib")
#include<cassert>
#include <stdexcept>

void ManagementDescriptorHeap::Initialize(ID3D12Device* device, ID3D12Resource* depthStencilResource, std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> swapChainResorces) {
	GenerateDescriptorHeap(device,rtvDescriptorHeap_,3,RTV);
	GenerateRTV(device,swapChainResorces,0);
	GenerateRenderTexture(device);
	GenerateSrvDescriptorHeap(device);
	GenerateDsvDescriptorHeap(device);
	GenerateDsvDesc(device, depthStencilResource);
}

void ManagementDescriptorHeap::GenerateDescriptorHeap(ID3D12Device* device, Microsoft::WRL::ComPtr<ID3D12DescriptorHeap>& descriptorHeap, UINT heap,int view) {
	switch (view){
	case 0:
		descriptorHeap = CreateDescriptorHeap(device, D3D12_DESCRIPTOR_HEAP_TYPE_RTV, heap, false);
		break;
	case 1:
		descriptorHeap = CreateDescriptorHeap(device, D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV, heap, true);
		break;
	case 2:
		descriptorHeap = CreateDescriptorHeap(device, D3D12_DESCRIPTOR_HEAP_TYPE_DSV, heap, false);
		break;
	}

}

void ManagementDescriptorHeap::GenerateRTV(ID3D12Device* device, std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> swapChainResources, int id) {
	rtvDesc_.Format = DXGI_FORMAT_R8G8B8A8_UNORM;//出力結果をSRGBに書き込む
	rtvDesc_.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;//2dテクスチャとして書き込む
	UINT index = nextRtvIndex_;
	nextRtvIndex_ += 2;
	rtvIndexById_[id] = index;

	UINT size = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	auto& handles = rtvHandlesById_[id];

	handles[0] = rtvDescriptorHeap_->GetCPUDescriptorHandleForHeapStart();
	handles[0].ptr += static_cast<SIZE_T>(index) * size;
	device->CreateRenderTargetView(swapChainResources[0].Get(), &rtvDesc_, handles[0]);

	handles[1] = handles[0];
	handles[1].ptr += size;
	device->CreateRenderTargetView(swapChainResources[1].Get(), &rtvDesc_, handles[1]);
}

void ManagementDescriptorHeap::GenerateRenderTexture(ID3D12Device* device) {
	UINT size = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);

	renderTextureRtvHandle_ = rtvDescriptorHeap_->GetCPUDescriptorHandleForHeapStart();

	renderTextureRtvHandle_.ptr += static_cast<SIZE_T>(nextRtvIndex_) * size;

	++nextRtvIndex_;
}

void ManagementDescriptorHeap::Release() {
	if (rtvDescriptorHeap_) {
		rtvDescriptorHeap_.Reset();
		rtvDescriptorHeap_ = nullptr;
	}

	if (srvDescriptorHeap_) {
		srvDescriptorHeap_.Reset();
		srvDescriptorHeap_ = nullptr;
	}

	if (dsvDescriptorHeap_) {
		dsvDescriptorHeap_.Reset();
		dsvDescriptorHeap_ = nullptr;
	}
	
}

Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> ManagementDescriptorHeap::CreateDescriptorHeap(ID3D12Device* device,
	D3D12_DESCRIPTOR_HEAP_TYPE heapType, UINT numDescriptors, bool shaderVisible) {
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> descriptorHeap = nullptr;
	D3D12_DESCRIPTOR_HEAP_DESC descriptorHeapDesc{};
	descriptorHeapDesc.Type = heapType;
	descriptorHeapDesc.NumDescriptors = numDescriptors;
	descriptorHeapDesc.Flags = shaderVisible ? D3D12_DESCRIPTOR_HEAP_FLAG_SHADER_VISIBLE : D3D12_DESCRIPTOR_HEAP_FLAG_NONE;
	HRESULT hr = device->CreateDescriptorHeap(&descriptorHeapDesc, IID_PPV_ARGS(&descriptorHeap));
	assert(SUCCEEDED(hr));
	return descriptorHeap;
}

void ManagementDescriptorHeap::GenerateSrvDescriptorHeap(ID3D12Device* device) {
	GenerateDescriptorHeap(device, srvDescriptorHeap_, capacity,SRV);
	srvDescriptorSize_ = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
}

void ManagementDescriptorHeap::GenerateDsvDescriptorHeap(ID3D12Device* device) {
	GenerateDescriptorHeap(device, dsvDescriptorHeap_, 1, DSV);
}

void ManagementDescriptorHeap::GenerateDsvDesc(ID3D12Device*device,ID3D12Resource* depthStencilResource) {
	dsvDesc_.Format = DXGI_FORMAT_D24_UNORM_S8_UINT;//Format。基本的にはResourceに合わせる
	dsvDesc_.ViewDimension = D3D12_DSV_DIMENSION_TEXTURE2D;//2dTexture
	//DSVHEAPの先頭にDSVを作る
	device->CreateDepthStencilView(depthStencilResource, &dsvDesc_, dsvDescriptorHeap_->GetCPUDescriptorHandleForHeapStart());
}


D3D12_CPU_DESCRIPTOR_HANDLE ManagementDescriptorHeap::GetRenderTextureSrvHandleCPU() const {
	D3D12_CPU_DESCRIPTOR_HANDLE handle = srvDescriptorHeap_->GetCPUDescriptorHandleForHeapStart();
	handle.ptr += srvDescriptorSize_ * nowHeap_;
	return handle;
}

D3D12_GPU_DESCRIPTOR_HANDLE ManagementDescriptorHeap::GetRenderTextureSrvHandleGPU() const {
	D3D12_GPU_DESCRIPTOR_HANDLE handle = srvDescriptorHeap_->GetGPUDescriptorHandleForHeapStart();
	handle.ptr += srvDescriptorSize_ * nowHeap_;
	return handle;
}

D3D12_CPU_DESCRIPTOR_HANDLE ManagementDescriptorHeap::GetDsvHandle() const {
	return dsvDescriptorHeap_->GetCPUDescriptorHandleForHeapStart();
}

void ManagementDescriptorHeap::UpdateDsv(ID3D12Device* device,ID3D12Resource* depthStencilResource) {
	GenerateDsvDesc(device, depthStencilResource);
}

SrvSlot ManagementDescriptorHeap::AllocateSrv(ID3D12Device* device) {
	UINT index = nowHeap_++;

	auto cpu = srvDescriptorHeap_->GetCPUDescriptorHandleForHeapStart();
	auto gpu = srvDescriptorHeap_->GetGPUDescriptorHandleForHeapStart();

	cpu.ptr += srvDescriptorSize_ * index;
	gpu.ptr += srvDescriptorSize_ * index;

	return { index,cpu,gpu };
}

D3D12_CPU_DESCRIPTOR_HANDLE ManagementDescriptorHeap::GetCPUPtr(UINT index) {
	D3D12_CPU_DESCRIPTOR_HANDLE cpuHan = srvDescriptorHeap_->GetCPUDescriptorHandleForHeapStart();
	cpuHan.ptr += srvDescriptorSize_ * index;
	return cpuHan;
}

D3D12_GPU_DESCRIPTOR_HANDLE ManagementDescriptorHeap::GetGPUPtr(UINT index) {
	D3D12_GPU_DESCRIPTOR_HANDLE gpuHan = srvDescriptorHeap_->GetGPUDescriptorHandleForHeapStart();
	gpuHan.ptr += srvDescriptorSize_ * index;
	return gpuHan;
}

void ManagementDescriptorHeap::RecreateRTV(ID3D12Device* device, std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> swapChainResources, int id) {
	device->CreateRenderTargetView(
		swapChainResources[0].Get(), &rtvDesc_, GetRtvHandles(id)[0]);

	device->CreateRenderTargetView(
		swapChainResources[1].Get(), &rtvDesc_, GetRtvHandles(id)[1]);
}

void ManagementDescriptorHeap::GrowSRVHeap(ID3D12Device* device) {
	UINT newCapacity = capacity * 2;
	Microsoft::WRL::ComPtr<ID3D12DescriptorHeap> newHeap;
	GenerateDescriptorHeap(device, newHeap,newCapacity,SRV);
	device->CopyDescriptorsSimple(
		nowHeap_,  // コピーする個数
		newHeap->GetCPUDescriptorHandleForHeapStart(),    // コピー先ヒープの先頭
		srvDescriptorHeap_->GetCPUDescriptorHandleForHeapStart(),     // コピー元ヒープの先頭
		D3D12_DESCRIPTOR_HEAP_TYPE_CBV_SRV_UAV);
	srvDescriptorHeap_.Swap(newHeap);
	capacity = newCapacity;
}

bool ManagementDescriptorHeap::GetGrowUp() {
	return nowHeap_ >= capacity;
}

ID3D12DescriptorHeap* ManagementDescriptorHeap::GetRtvDescriptorHeap()const { 
	return rtvDescriptorHeap_.Get();
}

D3D12_DESCRIPTOR_HEAP_DESC ManagementDescriptorHeap::GetRtvDescriptorHeapDesc() const { 
	return rtvDescriptorHeapDesc_; 
}

D3D12_RENDER_TARGET_VIEW_DESC ManagementDescriptorHeap::GetRtvDesc()const { 
	return rtvDesc_; 
}

D3D12_CPU_DESCRIPTOR_HANDLE ManagementDescriptorHeap::GetRtvStartHandle()const { 
	return rtvStartHandle_;
}

D3D12_CPU_DESCRIPTOR_HANDLE ManagementDescriptorHeap::GetRenderTextureRtvHandle() const { 
	return renderTextureRtvHandle_; 
}

ID3D12DescriptorHeap* ManagementDescriptorHeap::GetSrvDescriptorHeap() {
	return srvDescriptorHeap_.Get();
}

ID3D12DescriptorHeap* ManagementDescriptorHeap::GetDsvDescriptorHeap() {
	return dsvDescriptorHeap_.Get(); 
}

std::array<D3D12_CPU_DESCRIPTOR_HANDLE, 2> ManagementDescriptorHeap::GetRtvHandles(int id) {
	return rtvHandlesById_.at(id);
}

