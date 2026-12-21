#include "RenderTexture.h"
#include<cassert>
#include"core/internal/EmpSystems.h"

void RenderTexture::Initialize(
    ID3D12Device* device,
    UINT width,
    UINT height,
    D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle, UINT handleNum){

    rtv_ = rtvHandle;
    handleNum_ = handleNum;

    D3D12_RESOURCE_DESC desc{};

    desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    desc.Width = width;
    desc.Height = height;
    desc.DepthOrArraySize = 1;
    desc.MipLevels = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_TYPELESS;
    desc.SampleDesc.Count = 1;
    desc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

    D3D12_HEAP_PROPERTIES heap{};

    heap.Type = D3D12_HEAP_TYPE_DEFAULT;

    FLOAT clearColor[4] = {
    0.1f,0.25f,0.5f,1.0f
    };

    D3D12_CLEAR_VALUE clear{};

    clear.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    memcpy(clear.Color, clearColor, sizeof(clearColor));

    device->CreateCommittedResource(
        &heap,

        D3D12_HEAP_FLAG_NONE,

        &desc,

        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,

        &clear,

        IID_PPV_ARGS(texture_.GetAddressOf()));

    D3D12_RENDER_TARGET_VIEW_DESC rtvDesc{};

    rtvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    rtvDesc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;

    device->CreateRenderTargetView(
        texture_.Get(),

        &rtvDesc,

        rtv_);

    D3D12_SHADER_RESOURCE_VIEW_DESC srv{};

    srv.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    srv.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;

    srv.Texture2D.MipLevels = 1;

    srv.Shader4ComponentMapping =
        D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;

    device->CreateShaderResourceView(
        texture_.Get(),

        &srv,

        EmpSystems::GetInstance()->GetCPUPtr(handleNum_));
}

void RenderTexture::Begin(
    ID3D12GraphicsCommandList* cmd,
    D3D12_CPU_DESCRIPTOR_HANDLE dsv){
    
    D3D12_RESOURCE_BARRIER barrier{};

    barrier.Type =
        D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;

    barrier.Transition.pResource =
        texture_.Get();

    barrier.Transition.StateBefore =
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;

    barrier.Transition.StateAfter =
        D3D12_RESOURCE_STATE_RENDER_TARGET;

    cmd->ResourceBarrier(1, &barrier);

    cmd->OMSetRenderTargets(
        1,

        &rtv_,

        FALSE,

        &dsv);

    FLOAT clear[4] = { 0.1f,0.25f,0.5f,1.0f };

    cmd->ClearRenderTargetView(
        rtv_,

        clear,

        0,

        nullptr);
}

void RenderTexture::End(
    ID3D12GraphicsCommandList* cmd){

    D3D12_RESOURCE_BARRIER barrier{};

    barrier.Type =
        D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;

    barrier.Transition.pResource =
        texture_.Get();

    barrier.Transition.StateBefore =
        D3D12_RESOURCE_STATE_RENDER_TARGET;

    barrier.Transition.StateAfter =
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE;

    cmd->ResourceBarrier(1, &barrier);
}

void RenderTexture::Resize(ID3D12Device* device, UINT width, UINT height) {
    D3D12_RESOURCE_DESC desc{};

    desc.Dimension = D3D12_RESOURCE_DIMENSION_TEXTURE2D;
    desc.Width = width;
    desc.Height = height;
    desc.DepthOrArraySize = 1;
    desc.MipLevels = 1;
    desc.Format = DXGI_FORMAT_R8G8B8A8_TYPELESS;
    desc.SampleDesc.Count = 1;
    desc.Layout = D3D12_TEXTURE_LAYOUT_UNKNOWN;
    desc.Flags = D3D12_RESOURCE_FLAG_ALLOW_RENDER_TARGET;

    D3D12_HEAP_PROPERTIES heap{};

    heap.Type = D3D12_HEAP_TYPE_DEFAULT;

    FLOAT clearColor[4] = {
    0.1f,0.25f,0.5f,1.0f
    };

    D3D12_CLEAR_VALUE clear{};

    clear.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;

    memcpy(clear.Color, clearColor, sizeof(clearColor));

    ComPtr<ID3D12Resource> newTexture;

    HRESULT hr = device->CreateCommittedResource(
        &heap,
        D3D12_HEAP_FLAG_NONE,
        &desc,
        D3D12_RESOURCE_STATE_PIXEL_SHADER_RESOURCE,
        &clear,
        IID_PPV_ARGS(&newTexture));

    assert(SUCCEEDED(hr)&&"レンダー失敗してるよん");
    if (FAILED(hr)) {
        return;
    }

    texture_ = newTexture;

    D3D12_RENDER_TARGET_VIEW_DESC rtvDesc{};
    rtvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    rtvDesc.ViewDimension = D3D12_RTV_DIMENSION_TEXTURE2D;

    device->CreateRenderTargetView(
        texture_.Get(),
        &rtvDesc,
        rtv_);

    D3D12_SHADER_RESOURCE_VIEW_DESC srvDesc{};
    srvDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM_SRGB;
    srvDesc.ViewDimension = D3D12_SRV_DIMENSION_TEXTURE2D;
    srvDesc.Texture2D.MipLevels = 1;
    srvDesc.Shader4ComponentMapping =
        D3D12_DEFAULT_SHADER_4_COMPONENT_MAPPING;

    device->CreateShaderResourceView(
        texture_.Get(),
        &srvDesc,
        EmpSystems::GetInstance()->GetCPUPtr(handleNum_));
}

void RenderTexture::Release() {
    if (texture_) {
        texture_.Reset();
        texture_ = nullptr;
    }
}

D3D12_GPU_DESCRIPTOR_HANDLE RenderTexture::GetSRV() const{
    return EmpSystems::GetInstance()->GetGPUPtr(handleNum_);
}