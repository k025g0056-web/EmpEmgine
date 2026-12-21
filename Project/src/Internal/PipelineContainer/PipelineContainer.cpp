#include "PipelineContainer.h"
#include"internal/PipelineFactory/PipelineFactory.h"

void PipelineContainer::Initialize(ID3D12Device* device) {
	shaderCompiler_.Initialize();
	MakeObjectShaderPipeline(device);
	MakeParticleShaderPipeline(device);
}

Pipeline& PipelineContainer::GetPipeLine(const std::string& name) {
	auto it = pipelines_.find(name);

	if (it == pipelines_.end()) {
		return *pipelines_.at("Object");
	}

	return *it->second.get();
}

void PipelineContainer::Release() {
	pipelines_.clear();
	shaderCompiler_.Release();
}

void PipelineContainer::MakeObjectShaderPipeline(ID3D12Device* device) {

	PipelineDesc desc;
	std::unique_ptr<Pipeline> pipeline = std::make_unique<Pipeline>();
	std::wstring fileDir = L"Object3D/";
	desc.psPath = fileDir + L"Object3D";
	desc.vsPath = fileDir + L"Object3D";

	PipelineFactory::SetDefaultDesc(desc);
	desc.rootParam.push_back(
		{ RootParam::Type::CBV, 5, D3D12_SHADER_VISIBILITY_PIXEL });

	PipelineFactory::GenerateRootSignature(*pipeline, desc, device);
	PipelineFactory::GeneratePSO(*pipeline, desc, shaderCompiler_, device);
	pipelines_["Object"] = std::move(pipeline);
}

void PipelineContainer::MakeParticleShaderPipeline(ID3D12Device* device) {

	PipelineDesc desc;
	std::unique_ptr<Pipeline> pipeline = std::make_unique<Pipeline>();
	std::wstring fileDir = L"Particle/";
	desc.psPath = fileDir + L"Particle";
	desc.vsPath = fileDir + L"Particle";
	PipelineFactory::SetDefaultDesc(desc);
	desc.rootParam[1] = { RootParam::Type::SRVTABLE, 0, D3D12_SHADER_VISIBILITY_VERTEX, 1 };
	desc.cullMode = D3D12_CULL_MODE_FRONT;
	desc.depth.writeMask = D3D12_DEPTH_WRITE_MASK_ZERO;

	PipelineFactory::GenerateRootSignature(*pipeline, desc, device);
	PipelineFactory::GeneratePSO(*pipeline, desc, shaderCompiler_, device);
	pipelines_["Particle"] = std::move(pipeline);
}
