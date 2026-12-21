#include"DoubleTriangle.h"
#include"Internal/DX12Mechanics/DX12Mechanics.h"

void DoubleTriangle::Initialize(ID3D12Device* device) {
	Shape::Initialize(device, true);
	vertexResource = DX12Mechanics::CreateBufferResource(device, sizeof(VertexData) * 6);
	vertexBufferView_ = DX12Mechanics::GenerateVertexBufferView<VertexData>(vertexResource.Get(), 6);
}

void DoubleTriangle::Draw(ID3D12GraphicsCommandList* commandList, const Camera3d& camera, 
	const Transform3d&transform,int id) {
	ChangeTransform(transform);
	if (isTransformDirty_ || camera.IsDirty()) {
		transform3d_ = transform;
		wvpData->WVP = camera.GetWvp(transform3d_);
		wvpData->world = Affine(transform3d_);
		wvpData->WorldInverseTranspose = Transpose(Inverse(wvpData->world));
		isTransformDirty_ = false;
	}

	VertexData* vertexData = nullptr;
	//書き込むためのアドレス取得
	vertexResource->Map(0, nullptr, reinterpret_cast<void**>(&vertexData));
	//左下
	vertexData[0].position = { -0.5f,-0.5f,0.0f,1.0f };
	vertexData[0].texCoord = { 0.0f,1.0f };
	vertexData[0].normal = ToVec3(vertexData[0].position);

	//上
	vertexData[1].position = { 0.0f,0.5f,0.0f,1.0f };
	vertexData[1].texCoord = { 0.5f,0.0f };
	vertexData[1].normal = ToVec3(vertexData[1].position);

	//右下
	vertexData[2].position = { 0.5f,-0.5f,0.0f,1.0f };
	vertexData[2].texCoord = { 1.0f,1.0f };
	vertexData[2].normal = ToVec3(vertexData[2].position);

	//左下
	vertexData[3].position = { -0.5f,-0.5f,0.5f,1.0f };
	vertexData[3].texCoord = { 0.0f,1.0f };
	vertexData[3].normal = ToVec3(vertexData[3].position);

	//上
	vertexData[4].position = { 0.0f,0.0f,0.0f,1.0f };
	vertexData[4].texCoord = { 0.5f,0.0f };
	vertexData[4].normal = ToVec3(vertexData[4].position);

	//右下
	vertexData[5].position = { 0.5f,-0.5f,-0.5f,1.0f };
	vertexData[5].texCoord = { 1.0f,1.0f };
	vertexData[5].normal = ToVec3(vertexData[4].position);

	vertexResource->Unmap(0, nullptr);

	DrawCallVertex(commandList, vertexBufferView_,id, 6,1);
}

bool DoubleTriangle::GetEnableLight() { 
	return enableLight;
}

void DoubleTriangle::SetEnableLight(bool enable) { 
	enableLight = enable;
}