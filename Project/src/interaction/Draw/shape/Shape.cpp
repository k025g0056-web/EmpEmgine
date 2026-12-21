#include"Shape.h"
#include"Internal/DX12Mechanics/DX12Mechanics.h"
#pragma comment(lib,"d3d12.lib")
#pragma comment(lib,"dxgi.lib")
#include "core/wrapper/EmpEngine.h"

void Shape::Initialize(ID3D12Device* device,bool enableLighting) {
	GenerateWvpResource(device);
	GenerateMaterial(device, Vector4(1.0f, 1.0f, 1.0f, 1.0f),enableLighting);
}

void Shape::GenerateMaterial(ID3D12Device* device,const Vector4& color,bool enableLighting) {
	//マテリアル用のリソースを作る
	materialResource = DX12Mechanics::CreateBufferResource(device, sizeof(Material), 256);

	//書き込む溜めのアドレスを取得
	materialResource->Map(0, nullptr, reinterpret_cast<void**>(&materialData));

	materialData->color = color;

	materialData->enableLighting = enableLighting;

	materialData->uvTransform = MakeIdentity4x4();
	materialData->shininess = 32.0f;

}

void Shape::GenerateWvpResource(ID3D12Device * device) {
	wvpResource = DX12Mechanics::CreateBufferResource(device, sizeof(TransformationMatrix), 256);
	//書き込むためのアドレスを取得
	wvpResource->Map(0, nullptr, reinterpret_cast<void**>(&wvpData));

	//単位行列を書き込む
	wvpData->WVP = MakeIdentity4x4();
	wvpData->world = MakeIdentity4x4();
	wvpData->WorldInverseTranspose = MakeIdentity4x4();

}

void Shape::DrawCallVertex(ID3D12GraphicsCommandList* commandList,
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView,int id,int vertex, int spawnCount) {
	SetUpDrawCall(commandList, vertexBufferView,id);
	//描画！（DrawCall/ドローコール）。3頂点で１つのインスタンス。インスタンスについては今後
	commandList->DrawInstanced(vertex, spawnCount, 0, 0);
}

void Shape::DrawCallIndex(ID3D12GraphicsCommandList* commandList,
	D3D12_INDEX_BUFFER_VIEW indexBufferView, D3D12_VERTEX_BUFFER_VIEW vertexBufferView,
	int id, int index, int spawnCount) {
	commandList->IASetIndexBuffer(&indexBufferView);//IBVを設定
	SetUpDrawCall(commandList, vertexBufferView,id);
	commandList->DrawIndexedInstanced(index, spawnCount, 0, 0,0);
}

void Shape::SetColor(const Vector4& color) {
	materialData->color = color;
}

void Shape::Release() {
	if (vertexResource) {
		vertexResource.Reset();
		vertexResource = nullptr;
	}

	if (materialResource) {
		materialResource.Reset();
	}
	
	if (wvpResource) {
		wvpResource.Reset();
	}

}

void Shape::ChangeTransform(const Transform3d& transform) {
	if (transform3d_ == transform) {
		isTransformDirty_ = false;
	}
	else {
		isTransformDirty_ = true;
		transform3d_ = transform;
	}
}

void Shape::SetUpDrawCall(ID3D12GraphicsCommandList* commandList,
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView, int id) {
	commandList->IASetVertexBuffers(0, 1, &vertexBufferView);//VBVを設定
	//形状を設定。PSOに設定しているものとはまた別。同じ物を設定すると考えて置けば良い
	commandList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	//マテリアルCBufferの場所を設定
	commandList->SetGraphicsRootConstantBufferView(0, materialResource->GetGPUVirtualAddress());
	commandList->SetGraphicsRootConstantBufferView(1, wvpResource->GetGPUVirtualAddress());
	commandList->SetGraphicsRootDescriptorTable(2, ResolveTexture(id));
}

void Shape::SetUpCommonDrawState(ID3D12GraphicsCommandList* commandList,
	int id) {
	SetUpCommonDrawState(commandList);
	commandList->SetGraphicsRootDescriptorTable(2, ResolveTexture(id));
}

void Shape::SetUpCommonDrawState(ID3D12GraphicsCommandList* commandList) {
	commandList->IASetPrimitiveTopology(D3D_PRIMITIVE_TOPOLOGY_TRIANGLELIST);
	commandList->SetGraphicsRootConstantBufferView(0, materialResource->GetGPUVirtualAddress());
	commandList->SetGraphicsRootConstantBufferView(1, wvpResource->GetGPUVirtualAddress());
}

void Shape::DrawCallVertexOnly(ID3D12GraphicsCommandList* commandList,
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView, int vertex, int spawnCount) {
	commandList->IASetVertexBuffers(0, 1, &vertexBufferView);
	commandList->DrawInstanced(vertex, spawnCount, 0, 0);
}

D3D12_GPU_DESCRIPTOR_HANDLE Shape::ResolveTexture(int textureId) const {

	if (textureId<0) {
		textureId = EmpEngine::GetWhite1x1();
	}

	return EmpEngine::Resource().Texture().GetHandle(textureId);
}

ModelData Shape::ResolveModel(int modelId) const{
	return EmpEngine::Resource().Model().GetModel(modelId);
}

void Shape::SetUvTransForm(const Transform3d& uvTransform) {
	Matrix4x4 uvTransformMatrix = Affine3D22D(uvTransform);
	materialData->uvTransform = uvTransformMatrix;
}