#include "LoaderManager.h"

void LoaderManager::Initialize(ID3D12Device* device,
	ID3D12GraphicsCommandList* commandList,
	ID3D12CommandQueue* commandQueue,
	ID3D12CommandAllocator* commandAllocator) {
	managementTexture_.Initialize(device, commandList, commandQueue, commandAllocator);
	managementAudio_.Initialize();
}

void LoaderManager::Release() {
	managementTexture_.Release();
	managementAudio_.Release();
}

