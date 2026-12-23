#include"ManagementSwapChain.h"

void ManagementSwapChain::Initialize(int windowWidth, int windowHeight, ID3D12CommandQueue* commandQueue, HWND hwnd, IDXGIFactory7* dxgiFactory ) {
	swapChainDesc_ = {};
	swapChainDesc_.Width = static_cast<UINT>(windowWidth);//画面の幅。ウィンドウのクライアント領域を同じ物にしておく
	swapChainDesc_.Height = static_cast<UINT>(windowHeight);//画面の高さ。ウィンドウのクライアント領域を同じ物にしておく
	swapChainDesc_.Format = DXGI_FORMAT_R8G8B8A8_UNORM;//色の形式
	swapChainDesc_.SampleDesc.Count = 1;//マルチサンプルしない
	swapChainDesc_.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;//描画のターゲットとして利用する
	swapChainDesc_.BufferCount = 2;//ダブルバッファ
	swapChainDesc_.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;//モニタに映したら中身を破棄
	//コマンドキュー、ウィンドウハンドル、設定を渡して生成する
	HRESULT hr = dxgiFactory->CreateSwapChainForHwnd(
		commandQueue, hwnd, &swapChainDesc_, nullptr,
		nullptr, reinterpret_cast<IDXGISwapChain1**>(swapChain_.GetAddressOf()));
	assert(SUCCEEDED(hr));

	PullTheSwapChain();
}

void ManagementSwapChain::Release() {
	ReleaseSwapChainBuffers();
	swapChain_.Reset();
	swapChain_ = nullptr;
}

void ManagementSwapChain::Resize(UINT width, UINT height) {
	HRESULT hr = swapChain_->ResizeBuffers(
		2,                          // バッファ数
		width,
		height,
		DXGI_FORMAT_R8G8B8A8_UNORM, // Initializeで指定した形式
		0);

	assert(SUCCEEDED(hr));

	swapChainDesc_.Width = width;
	swapChainDesc_.Height = height;
}

void ManagementSwapChain::PullTheSwapChain() {
	HRESULT hr = swapChain_->GetBuffer(0, IID_PPV_ARGS(&swapChainResources_[0]));
	//上手く取得出来なければ起動できない
	assert(SUCCEEDED(hr));
	hr = swapChain_->GetBuffer(1, IID_PPV_ARGS(&swapChainResources_[1]));
	assert(SUCCEEDED(hr));
}
 
void ManagementSwapChain::ReleaseSwapChainBuffers() {
	for (auto& swap:swapChains_) {
		if (swap.second.buffer[0]) {
			swap.second.buffer[0].Reset();
			swap.second.buffer[0] = nullptr;
		}

		if (swap.second.buffer[1]) {
			swap.second.buffer[1].Reset();
			swap.second.buffer[1] = nullptr;
		}
	}
}

IDXGISwapChain4* ManagementSwapChain::GetSwapChain(int i) const { 
	return swapChains_.find(swapChains_.begin(), swapChains_.end());
}

Microsoft::WRL::ComPtr<IDXGISwapChain4> ManagementSwapChain::GetSwapChainComPtr(int i) { 
	return swapChains_[i].swapChain_;
}

DXGI_SWAP_CHAIN_DESC1 ManagementSwapChain::GetSwapChainDesc() { 
	return swapChainDesc_; 
}

const std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2>& ManagementSwapChain::GetSwapChainResources(int i) { 
	return swapChains_[i].buffer;
}
