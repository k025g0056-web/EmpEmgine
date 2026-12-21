#include"ManagementCommand.h"
#pragma comment(lib,"d3d12.lib")
#pragma comment(lib,"dxgi.lib")

void ManagementCommand::Initialize(ID3D12Device* device) {
	GenerateCommandQueue(device);
	GenerateCommandAllocator(device,frameAllocators_[0]);
	GenerateCommandAllocator(device, frameAllocators_[1]);
	GenerateCommandList(device);
	GenerateFence(device);
}

void ManagementCommand::GenerateCommandQueue(ID3D12Device* device) {
	//コマンドキューの生成
	commandQueueDesc_ = {};

	HRESULT hr_ = device->CreateCommandQueue(&commandQueueDesc_,
		IID_PPV_ARGS(&commandQueue_));
	//コマンドキューの生成が上手く行かなかったので実行出来ない
	assert(SUCCEEDED(hr_));
}

void ManagementCommand::GenerateCommandAllocator(ID3D12Device* device,Microsoft::WRL::ComPtr<ID3D12CommandAllocator>& commandAllocator) {
	HRESULT hr_ = device->CreateCommandAllocator(D3D12_COMMAND_LIST_TYPE_DIRECT,
		IID_PPV_ARGS(&commandAllocator));
	//コマンドアロケーターの生成がうまくいかなかったので生成できない
	assert(SUCCEEDED(hr_));
}

void ManagementCommand::GenerateCommandList(ID3D12Device* device) {
	HRESULT hr_ = device->CreateCommandList(0, D3D12_COMMAND_LIST_TYPE_DIRECT,
		frameAllocators_[0].Get(), nullptr, IID_PPV_ARGS(&commandList_));
	//コマンドリストの生成が上手く行かなかったので起動できない
	assert(SUCCEEDED(hr_));
}

void ManagementCommand::LoadCommand(IDXGISwapChain4* swapChain, const RTV& rtvHandles, const SCR& swapChainResources, ID3D12DescriptorHeap* dsvDescriptorHeap) {
	frameFenceValues_[backBufferIndex] = nextFenceValue_;

	//これから書き込むバックバッファのインデックスを取得
	backBufferIndex = swapChain->GetCurrentBackBufferIndex();
	//バリアを張る

	PutUpABarrier(swapChainResources, backBufferIndex);

	SettingDsvHandle(dsvDescriptorHeap, rtvHandles, backBufferIndex);

	commandList_->ClearDepthStencilView(dsvHandle_, D3D12_CLEAR_FLAG_DEPTH, 1.0f, 0, 0, nullptr);

	//指定した色で画面全体をクリアする
	commandList_->ClearRenderTargetView(rtvHandles[backBufferIndex], clearColor_,
		0, nullptr);
	
}

void ManagementCommand::SetRenderTarget(D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle, D3D12_CPU_DESCRIPTOR_HANDLE dsvHandle) {
	commandList_->OMSetRenderTargets(1, &rtvHandle, false, &dsvHandle);
}

void ManagementCommand::KickCommand(IDXGISwapChain4* swapChain) {
	PutUpReBarrier();
	//コマンドリストの内容を確定させる。全てのコマンドを積んでからCloseすること
	HRESULT hr = commandList_->Close();
	assert(SUCCEEDED(hr));

	Excute();

	SendSignal();

	WaitingGPU();

	//GPUとOSに画面の交換を行うように通知する
	Present(swapChain);
	//次フレーム用のコマンドリストを準備
	hr = frameAllocators_[backBufferIndex]->Reset();
	assert(SUCCEEDED(hr));
	hr = commandList_->Reset(frameAllocators_[backBufferIndex].Get(), nullptr);
	assert(SUCCEEDED(hr));
}

void ManagementCommand::PutUpABarrier(const SCR& swapChainResources, unsigned int index) {
	//今回のバリアはTransition
	barrier_.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
	//Noneにしておく
	barrier_.Flags = D3D12_RESOURCE_BARRIER_FLAG_NONE;
	//バリアを張る対象のリソース。現在のバックバッファに対して行う
	barrier_.Transition.pResource = swapChainResources[index].Get();
	//遷移前（現在）のResourceState
	barrier_.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
	//遷移後のResource
	barrier_.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
	//TransitionBarrierを張る
	commandList_->ResourceBarrier(1, &barrier_);

}

void ManagementCommand::PutUpReBarrier() {
	//画面に描く処理は全て終わり、画面に映すので、状態を遷移
	//今回はRenderTargetからPresentにする
	barrier_.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
	barrier_.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;
	//TransitionBarrierを張る
	commandList_->ResourceBarrier(1, &barrier_);
}

void ManagementCommand::GenerateFence(ID3D12Device* device) {
	HRESULT hr = device->CreateFence(nextFenceValue_, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence_));
	assert(SUCCEEDED(hr));

	fenceEvent_ = CreateEvent(NULL, FALSE, FALSE, NULL);
	assert(fenceEvent_!=nullptr);
}

void ManagementCommand::SendSignal() {
	//Fenceの値を更新
	nextFenceValue_++;
	//GPUがここまでたどりついたときにFenceの値を指定した値に代入するようにSignalを送る
	commandQueue_->Signal(fence_.Get(),nextFenceValue_);
}

void ManagementCommand::WaitingGPU() {
	//Fenceの値が指定したSignal値にたどりついてるか確認する
	//GetCompletedValueの初期値はFence作成時に渡した初期値
	if (fence_->GetCompletedValue()<nextFenceValue_) {
		//指定したSignalにたどりついていないので、たどりつくまで待つようにイベントを設定する
		fence_->SetEventOnCompletion(nextFenceValue_, fenceEvent_);
		//イベントを待つ
		WaitForSingleObject(fenceEvent_, INFINITE);
	}
}

void ManagementCommand::FenceRelease() {
	CloseHandle(fenceEvent_);
	fence_.Reset();
}

void ManagementCommand::CommandRelease() {
	commandList_.Reset();
	frameAllocators_[0].Reset();
	frameAllocators_[1].Reset();
	commandQueue_.Reset();
}

void ManagementCommand::SettingDsvHandle(ID3D12DescriptorHeap* dsvDescriptorHeap, const RTV&rtvHandle,UINT backBufferIndex) {
	dsvHandle_ = dsvDescriptorHeap->GetCPUDescriptorHandleForHeapStart();
	commandList_->OMSetRenderTargets(1, &rtvHandle[backBufferIndex], false, &dsvHandle_);
}

void ManagementCommand::SetRSViewPort(D3D12_VIEWPORT viewPort) {
	commandList_->RSSetViewports(1, &viewPort);
}

void ManagementCommand::SetRSScissorRects(D3D12_RECT scissorRect) {
	commandList_->RSSetScissorRects(1, &scissorRect);
}

void ManagementCommand::SetRootSignature(ID3D12RootSignature* rootSignature) {
	commandList_->SetGraphicsRootSignature(rootSignature);
}

void ManagementCommand::SetPipelineState(ID3D12PipelineState* graphicsPipelineState) {
	commandList_->SetPipelineState(graphicsPipelineState);
}

void ManagementCommand::SetDescriptorHeaps(ID3D12DescriptorHeap* srvDescriptorHeap) {
	ID3D12DescriptorHeap* descriptorHeaps[] = { srvDescriptorHeap };
	commandList_->SetDescriptorHeaps(1, descriptorHeaps); // ← これがないとエラー！
}

void ManagementCommand::WaitCompleteCommand() {
	SendSignal();
	if (fence_.Get()->GetCompletedValue()!=nextFenceValue_) {
		HANDLE event = CreateEvent(nullptr, false, false, nullptr);
		fence_.Get()->SetEventOnCompletion(nextFenceValue_, event);
		if (event!=0) {
			WaitForSingleObject(event, INFINITE);
			CloseHandle(event);
		}
	}
}

void ManagementCommand::Excute() {
	ID3D12CommandList* commandLists[] = { commandList_.Get() };
	commandQueue_->ExecuteCommandLists(1, commandLists);

}

void ManagementCommand::Present(IDXGISwapChain4* swapChain) {
	swapChain->Present(isVsnc_, 0);
}

ID3D12CommandQueue* ManagementCommand::GetCommandQueue() const { 
	return commandQueue_.Get(); 
}

ID3D12CommandAllocator* ManagementCommand::GetCommandAllocator()const { 
	return frameAllocators_[backBufferIndex].Get();
}

ID3D12GraphicsCommandList* ManagementCommand::GetCommandList()const { 
	return commandList_.Get();
}

HANDLE ManagementCommand::GetFenceEvent() {
	return fenceEvent_; 
}

uint64_t& ManagementCommand::GetFenceValue() { 
	return frameFenceValues_[backBufferIndex]; 
}

ID3D12Fence* ManagementCommand::GetFence() {
	return fence_.Get(); 
}

void ManagementCommand::SetClearColor(Vector4 color) {
	clearColor_[0] = color.x;
	clearColor_[1] = color.y;
	clearColor_[2] = color.z;
	clearColor_[3] = color.w;
}

void ManagementCommand::WaitForGPU() {
	SendSignal();
	WaitingGPU();
}

void ManagementCommand::SetIsVsnc_(bool flag) { 
	isVsnc_ = static_cast<int>(flag); 
}