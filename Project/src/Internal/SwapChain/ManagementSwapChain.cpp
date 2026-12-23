#include"ManagementSwapChain.h"

void ManagementSwapChain::Initialize(int windowWidth, int windowHeight, ID3D12CommandQueue* commandQueue, HWND hwnd, IDXGIFactory7* dxgiFactory ) {
	GenerateSwapChain(windowWidth, windowHeight, commandQueue, hwnd, dxgiFactory, 0);
}

void ManagementSwapChain::GenerateSwapChain(int windowWidth, int windowHeight, ID3D12CommandQueue* comanndQueue, HWND hwnd, IDXGIFactory7* dxgiFactory, int id) {
	if (swapChains_.contains(id)) {
		return;
	}

	SwapchainData data{};
	GenerateDesc(windowWidth, windowHeight, data.desc_);

	Microsoft::WRL::ComPtr<IDXGISwapChain1> chain;
	HRESULT hr = dxgiFactory->CreateSwapChainForHwnd(
		comanndQueue, hwnd, &data.desc_, nullptr, nullptr,
		chain.GetAddressOf());

	if (FAILED(hr)) {
		return;
	}

	hr = chain.As(&data.swapChain_);
	if (FAILED(hr)) {
		return;
	}

	swapChains_.emplace(id, std::move(data));
	PullTheSwapChain(id);
}

void ManagementSwapChain::GenerateDesc(int windowWidth, int windowHeight,DXGI_SWAP_CHAIN_DESC1& desc) {
	desc = {};
	desc.Width = static_cast<UINT>(windowWidth);//画面の幅。ウィンドウのクライアント領域を同じ物にしておく
	desc.Height = static_cast<UINT>(windowHeight);//画面の高さ。ウィンドウのクライアント領域を同じ物にしておく
	desc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;//色の形式
	desc.SampleDesc.Count = 1;//マルチサンプルしない
	desc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;//描画のターゲットとして利用する
	desc.BufferCount = 2;//ダブルバッファ
	desc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;//モニタに映したら中身を破棄
	//コマンドキュー、ウィンドウハンドル、設定を渡して生成する

}

void ManagementSwapChain::Resize(UINT width, UINT height, int id) {
	HRESULT hr = GetSwapChain(id)->ResizeBuffers(
		2,                          // バッファ数
		width,
		height,
		DXGI_FORMAT_R8G8B8A8_UNORM, // Initializeで指定した形式
		0);

	assert(SUCCEEDED(hr));

	GetSwapChainDesc(id).Width = width;
	GetSwapChainDesc(id).Height = height;
}

void ManagementSwapChain::PullTheSwapChain(int id) {
	HRESULT hr = GetSwapChain(id)->GetBuffer(0, IID_PPV_ARGS(&GetSwapChainResources(id)[0]));
	//上手く取得出来なければ起動できない
	assert(SUCCEEDED(hr));
	hr = GetSwapChain(id)->GetBuffer(1, IID_PPV_ARGS(&GetSwapChainResources(id)[1]));
	assert(SUCCEEDED(hr));
}

void ManagementSwapChain::Release() {
	ReleaseSwapChainBuffers();
	ReleaseSwapChain();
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

void ManagementSwapChain::ReleaseSwapChainBuffer(int id) {
	if (GetSwapChainResources(id)[0]) {
		GetSwapChainResources(id)[0].Reset();
		GetSwapChainResources(id)[0] = nullptr;
	}

	if (GetSwapChainResources(id)[1]) {
		GetSwapChainResources(id)[1].Reset();
		GetSwapChainResources(id)[1] = nullptr;
	}
}

void ManagementSwapChain::ReleaseSwapChain() {
	for (auto& swap:swapChains_) {
		if (swap.second.swapChain_) {
			swap.second.swapChain_.Reset();
			swap.second.swapChain_ = nullptr;
		}
	}
}

IDXGISwapChain4* ManagementSwapChain::GetSwapChain(int id) const { 
	auto it = swapChains_.find(id);

	if (it == swapChains_.end()) {
		return nullptr;
	}

	return it->second.swapChain_.Get();
}

Microsoft::WRL::ComPtr<IDXGISwapChain4> ManagementSwapChain::GetSwapChainComPtr(int id) { 
	auto it = swapChains_.find(id);

	if (it == swapChains_.end()) {
		return nullptr;
	}

	return it->second.swapChain_;
}

DXGI_SWAP_CHAIN_DESC1& ManagementSwapChain::GetSwapChainDesc(int id) { 
	return swapChains_.at(id).desc_;
}

std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2>& ManagementSwapChain::GetSwapChainResources(int id) { 
	auto it = swapChains_.find(id);

	if (it == swapChains_.end()) {
		std::array<Microsoft::WRL::ComPtr<ID3D12Resource>, 2> buf = {};
		return buf;
	}

	return it->second.buffer;
}
