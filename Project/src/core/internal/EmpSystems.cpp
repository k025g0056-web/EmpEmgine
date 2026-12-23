#include"EmpSystems.h"
#include"ClashHandler/CrashHandler.h"
#include"Log/ManagementLog.h"
#include"Scene/wrapper/SceneSystem.h"
#include<cassert>
#include"Interaction/Input/Input.h"
#include"Internal/DX12Mechanics/DX12Mechanics.h"

EmpSystems* EmpSystems::GetInstance() {
	static EmpSystems instance;
	return &instance;
}

void EmpSystems::Initialize(int kWindowWidth, int kWindowHeight) {
	//誰も捕捉しなかった場合に(Unhandled)、捕捉する関数を登録
	//main関数が始まってすぐに登録すると良い
	HRESULT hr = CoInitializeEx(nullptr, COINIT_MULTITHREADED);
	assert(SUCCEEDED(hr) || hr == RPC_E_CHANGED_MODE);
	SetUnhandledExceptionFilter(CrashHandler::ExportDump);
	managementWindow_.Initialize(kWindowWidth, kWindowHeight);
	//debug initializeの場所ん
	managementDebug_.EnableDebugLayerWrapping();
	ManagementLog::Initialize();
	managementDXGIFactory_.Initialize();
	managementDXGIFactory_.DecideAdapter();
	Input::GetInstance()->Initialize(managementWindow_.GetHwnd(0));
	managementDevice_.CreateDevice(managementDXGIFactory_.GetUseAdapter());
	cameraResource_ = DX12Mechanics::CreateBufferResource(
		managementDevice_.GetDevice(), sizeof(Vector4), 256);
	cameraResource_->Map(0, nullptr, reinterpret_cast<void**>(&cameraData_));
	*cameraData_ = { 0.0f, 0.0f, 0.0f, 1.0f };
	managementDebug_.ErrorDetection(managementDevice_.GetDevice());
	managementCommand_.Initialize(managementDevice_.GetDevice());
	managementSwapChain_.Initialize(kWindowWidth, kWindowHeight, managementCommand_.GetCommandQueue(), managementWindow_.GetHwnd(0), managementDXGIFactory_.GetDXGIFactory());
	managementViewPort_.Initialize(managementDevice_.GetDevice(), kWindowWidth, kWindowHeight);
	managementDescriptHeap_.Initialize(managementDevice_.GetDevice(),managementViewPort_.GetDepthStencilResource(),managementSwapChain_.GetSwapChainResources(0));
#ifdef USE_IMGUI
	mymGui_.Initialize(managementWindow_.GetHwnd(0), managementDevice_.GetDevice(),
		managementSwapChain_.GetSwapChainDesc(0), managementDescriptHeap_.GetRtvDesc(),
		managementDescriptHeap_.GetSrvDescriptorHeap());
#endif // USE_IMGUI
	SrvSlot srv = managementDescriptHeap_.AllocateSrv(managementDevice_.GetDevice());
	renderTexture_.Initialize(
		managementDevice_.GetDevice(),
		kWindowWidth,
		kWindowHeight,
		managementDescriptHeap_.GetRenderTextureRtvHandle(),srv.index);
	loader_.Initialize(managementDevice_.GetDevice(),managementCommand_.GetCommandList(),managementCommand_.GetCommandQueue(),managementCommand_.GetCommandAllocator());
	white1x1 = loader_.Texture().Load("white1x1.png");

	managementLighting_.Initialize(managementDevice_.GetDevice());
	drawManager_.Initialize(managementDevice_.GetDevice());
	drawManager_.SetPostDrawFunc([this]() {PostDraw(); });
	framerate_.Initialize();
	pipelinecontainer_.Initialize(managementDevice_.GetDevice());
	Particle3D::SetPipeline(&pipelinecontainer_.GetPipeLine("Particle"));
	Model::SetPipeline(&pipelinecontainer_.GetPipeLine("Object"));
	std::random_device seedGenerator;
	std::mt19937 randomEngine(seedGenerator());
	randomEngine_ = randomEngine;
}

int EmpSystems::ProcessMessage() {
	MSG msg{};
	while (PeekMessage(&msg, NULL, 0, 0, PM_REMOVE)) { // ★if→while
		TranslateMessage(&msg);
		DispatchMessage(&msg);
		if (msg.message == WM_QUIT) {
			return 1;
		}
	}
	return 0;
}

void EmpSystems::Finalize() {
	Release();
	CoUninitialize();
#ifdef _DEBUG
	managementDebug_.DebugReportLiveObject();
#endif
}

void EmpSystems::SetWindowSize(unsigned int index, int windowWidth, int windowHeight) {
	managementWindow_.SetWindowSize(index, windowWidth, windowHeight);
}

void EmpSystems::Begin() {
	Input::GetInstance()->InputAllUpdate();
	ResizeWindow();
	drawManager_.ResetUsedCount();
	managementCommand_.LoadCommand(
		managementSwapChain_.GetSwapChain(0), 
		managementDescriptHeap_.GetRtvHandles(0),
		managementSwapChain_.GetSwapChainResources(0),
		managementDescriptHeap_.GetDsvDescriptorHeap());

#ifdef USE_IMGUI
	mymGui_.Begin();
	mymGui_.MakeDockSpace();
	framerate_.GUI();
	renderTexture_.Begin(managementCommand_.GetCommandList(), managementDescriptHeap_.GetDsvHandle());
#endif // USE_IMGUI
	drawManager_.SetCommandList(managementCommand_.GetCommandList());
#ifdef USE_IMGUI
	ImGui::Begin("Editor");
	ImGui::DockSpace(ImGui::GetID("EditorDockSpace"));
	ImGui::End();
#endif // USE_IMGUI
	managementWindow_.GUI();
	
}

void EmpSystems::End() {
#ifdef USE_IMGUI
	
	renderTexture_.End(managementCommand_.GetCommandList());

	UINT backBufferIndex = managementSwapChain_.GetSwapChain(0)->GetCurrentBackBufferIndex();
	managementCommand_.SetRenderTarget(
		managementDescriptHeap_.GetRtvHandles(0)[backBufferIndex],
		managementDescriptHeap_.GetDsvHandle());
	ImGuiViewport* viewport = ImGui::GetMainViewport();
	ImGui::PushStyleVar(ImGuiStyleVar_WindowPadding, ImVec2(0.0f, 0.0f));
	
	ImGui::Begin("Scene");

	ImVec2 sceneSize = ImGui::GetContentRegionAvail();
	if (sceneSize.x > 0.0f && sceneSize.y > 0.0f) {
		ImGui::Image(
			(ImTextureID)renderTexture_.GetSRV().ptr,
			sceneSize);
	}

	ImGui::End();
	ImGui::PopStyleVar();
	mymGui_.End(managementDescriptHeap_.GetSrvDescriptorHeap(), managementCommand_.GetCommandList());
#endif // USE_IMGUI

	managementCommand_.KickCommand(managementSwapChain_.GetSwapChain(0));
#ifdef USE_IMGUI
	mymGui_.RenderViewPort();
#endif // USE_IMGUI

	framerate_.Update();
	managementCommand_.SetIsVsnc_(framerate_.GetIsVsnc());
}

void EmpSystems::Release() {
	Input::GetInstance()->Finalize();
	managementCommand_.WaitForGPU();
	mymGui_.Release();
	drawManager_.Release();
	managementLighting_.Release();
	if (cameraResource_) {
		cameraResource_->Unmap(0, nullptr);
		cameraResource_.Reset();
		cameraData_ = nullptr;
	}

	loader_.Release();
	managementViewPort_.Release();
	managementDescriptHeap_.Release();
	managementSwapChain_.Release();
	managementCommand_.FenceRelease();
	managementCommand_.CommandRelease();
	managementDevice_.Release();
	managementDXGIFactory_.Release();
	managementDebug_.Release();
	managementWindow_.Release();
	pipelinecontainer_.Release();
	renderTexture_.Release();
}


void EmpSystems::PostDraw() {
	managementCommand_.SetRSViewPort(managementViewPort_.GetViewPort());
	managementCommand_.SetRSScissorRects(managementViewPort_.GetScissorRect());
	//ここは後々変更する
	managementCommand_.SetRootSignature(pipelinecontainer_.GetPipeLine("Object").GetRootSignature());
	managementCommand_.SetPipelineState(pipelinecontainer_.GetPipeLine("Object").GetPSO(kBlendModeNone));

	managementCommand_.SetDescriptorHeaps(managementDescriptHeap_.GetSrvDescriptorHeap());
	managementLighting_.DrawCall(managementCommand_.GetCommandList());
	const Vector3& cameraPosition = SceneSystem::GetCamera()->GetCameraPosition();
	cameraData_->x = cameraPosition.x;
	cameraData_->y = cameraPosition.y;
	cameraData_->z = cameraPosition.z;
	managementCommand_.GetCommandList()->SetGraphicsRootConstantBufferView(
		4, cameraResource_->GetGPUVirtualAddress());
}

void EmpSystems::LightGUI() {
	managementLighting_.GUI();
}

void EmpSystems::SetWindowColor(Vector4 color) {
	managementCommand_.SetClearColor(color);
}

void EmpSystems::DrawLight() {   
	drawManager_.Draw<Sphere>(
		Transform3d{ {0.05f,0.05f,0.05f},{0.0f,0.0f,0.0f},managementLighting_.GetDirectionalLight()->GetDirection()},
		Vector4{ 1.0f,1.0f,1.0f,1.0f }, white1x1);
}

void EmpSystems::RebindRenderTarget() {
#ifdef USE_IMGUI
	// ImGui有効時はrenderTexture_へ描画してるので、そのRTVを使ってDSVごと張り直す
	managementCommand_.SetRenderTarget(
		managementDescriptHeap_.GetRenderTextureRtvHandle(),
		managementDescriptHeap_.GetDsvHandle());
#else
	// ImGui無効時はバックバッファへ直接描画してるので、現在のバックバッファを使う
	UINT backBufferIndex = managementSwapChain_.GetSwapChain(0)->GetCurrentBackBufferIndex();
	managementCommand_.SetRenderTarget(
		managementDescriptHeap_.GetRtvHandles(0)[backBufferIndex],
		managementDescriptHeap_.GetDsvHandle());
#endif
}

void EmpSystems::ResizeWindow() {
	if (!managementWindow_.GetResizePending(0)) {
		return;
	}

	const UINT width = managementWindow_.GetPendingWidth(0);
	const UINT height = managementWindow_.GetPendingHeight(0);

	managementWindow_.SetResizePending(false,0);

	if (width==0||height==0) {
		return;
	}

	const auto currentSize = managementSwapChain_.GetSwapChainDesc(0);

	if (width == currentSize.Width &&
		height == currentSize.Height) {
		return;
	}

	managementCommand_.WaitForGPU();

	managementSwapChain_.ReleaseSwapChainBuffer(0);
	managementSwapChain_.Resize(width, height,0);
	managementSwapChain_.PullTheSwapChain(0);
	managementDescriptHeap_.RecreateRTV(managementDevice_.GetDevice(), managementSwapChain_.GetSwapChainResources(0),0);
	managementViewPort_.Resize(managementDevice_.GetDevice(), width, height);
	managementDescriptHeap_.UpdateDsv(managementDevice_.GetDevice(),managementViewPort_.GetDepthStencilResource());
	renderTexture_.Resize(managementDevice_.GetDevice(), width, height);
	SceneSystem::SetWidth(width);
	SceneSystem::SetHeight(height);
}

SrvSlot EmpSystems::GetHeapId() {
	if (managementDescriptHeap_.GetGrowUp()) {
		managementCommand_.WaitForGPU();

#ifdef USE_IMGUI
		mymGui_.ShutDownD12();
#endif

		managementDescriptHeap_.GrowSRVHeap(
			managementDevice_.GetDevice());

#ifdef USE_IMGUI
		mymGui_.InitialD12(
			managementDevice_.GetDevice(),
			managementSwapChain_.GetSwapChainDesc(0),
			managementDescriptHeap_.GetRtvDesc(),
			managementDescriptHeap_.GetSrvDescriptorHeap());
#endif
	}

	return managementDescriptHeap_.AllocateSrv(
		managementDevice_.GetDevice());
}

Pipeline& EmpSystems::GetPipeLine(const std::string& name) {
	return pipelinecontainer_.GetPipeLine(name);
}

LoaderManager& EmpSystems::Resource() { 
	return loader_; 
}

void EmpSystems::Signal() {
	managementCommand_.WaitForGPU();
}

DrawManager& EmpSystems::Draw() {
	return drawManager_; 
}

float EmpSystems::DeltaTime() { 
	return framerate_.GetDeltaTime();
}

int EmpSystems::GetWhite1x1() { 
	return white1x1;
}

D3D12_CPU_DESCRIPTOR_HANDLE EmpSystems::GetCPUPtr(UINT index) {
	return managementDescriptHeap_.GetCPUPtr(index);
}

D3D12_GPU_DESCRIPTOR_HANDLE EmpSystems::GetGPUPtr(UINT index) {
	return managementDescriptHeap_.GetGPUPtr(index);
}

Math EmpSystems::GetMath() {
	return math_; 
}

DataFile EmpSystems::Data() { 
	return dataFile_;
}