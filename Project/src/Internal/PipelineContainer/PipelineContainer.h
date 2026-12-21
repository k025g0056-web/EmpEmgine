#pragma once
#include"DataModel/PipelineSet.h"
#include<d3d12.h>
#include"Internal/ShaderCompiler/ShaderCompiler.h"
#include<unordered_map>
#include<memory>

class PipelineContainer{
	ShaderCompiler shaderCompiler_;
	std::unordered_map<std::string, std::unique_ptr<Pipeline>> pipelines_;

	Pipeline object;
	Pipeline particle;

	void MakeObjectShaderPipeline(ID3D12Device* device);
	void MakeParticleShaderPipeline(ID3D12Device* device);

public:
	void Initialize(ID3D12Device* device);
	void Release();
	Pipeline& GetPipeLine(const std::string& name);

	Pipeline& GetObjectPipe() { return object; }
	Pipeline& GetPartoclePipe() { return particle; }

};

