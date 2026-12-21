#include "PipelineContainer.h"
#include"internal/PipelineFactory/PipelineFactory.h"

void PipelineContainer::Initialize(ID3D12Device* device) {
	shaderCompiler_.Initialize();
	MakeObjectShaderPipeline(device);
	MakeParticleShaderPipeline(device);
}

void PipelineContainer::Release() {
	shaderCompiler_.Release();
}

void PipelineContainer::MakeObjectShaderPipeline(ID3D12Device* device) {

	PipelineDesc desc;
	std::wstring fileDir = L"Object3D/";
	desc.psPath = fileDir + L"Object3D";
	desc.vsPath = fileDir + L"Object3D";

	PipelineFactory::SetDefaultDesc(desc);
	desc.rootParam.push_back(
		{ RootParam::Type::CBV, 5, D3D12_SHADER_VISIBILITY_PIXEL });

	PipelineFactory::GenerateRootSignature(object, desc, device);
	PipelineFactory::GeneratePSO(object, desc, shaderCompiler_, device);
}

void PipelineContainer::MakeParticleShaderPipeline(ID3D12Device* device) {

	PipelineDesc desc;
	std::wstring fileDir = L"Particle/";
	desc.psPath = fileDir + L"Particle";
	desc.vsPath = fileDir + L"Particle";
	PipelineFactory::SetDefaultDesc(desc);
	desc.rootParam[1] = { RootParam::Type::SRVTABLE, 0, D3D12_SHADER_VISIBILITY_VERTEX, 1 };
	desc.cullMode = D3D12_CULL_MODE_FRONT;
	desc.depth.writeMask = D3D12_DEPTH_WRITE_MASK_ZERO;

	PipelineFactory::GenerateRootSignature(particle, desc, device);
	PipelineFactory::GeneratePSO(particle, desc, shaderCompiler_, device);
}
