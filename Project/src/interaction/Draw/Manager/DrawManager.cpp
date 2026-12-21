#include"DrawManager.h"

void DrawManager::Initialize(ID3D12Device* device) {
	device_ = device; 
}

void DrawManager::ResetUsedCount() {
	usedTriangle_ = 0;
	usedDoubleTriangle_ = 0;
	usedSprite_ = 0;
	usedSphere_ = 0;
	for (auto& [id, pool] : modelPools_) {
		pool.used = 0;
	}

	for (auto& [id, pool] : particlePools_) {
		pool.used = 0;
	}
}

void DrawManager::Clear() {
	triangles_.clear();
	doubleTriangle_.clear();
	sprite_.clear();
	sphere_.clear();
	
	for (auto& [id, pool] : particlePools_) {
		pool.used = 0;
	}

	for (auto& [id, pool] : modelPools_) {
		pool.used = 0;
	}

}

void DrawManager::Release() {
	for (auto& tri:triangles_) {
		tri.Release();
	}

	for (auto& dou:doubleTriangle_) {
		dou.Release();
	}

	for (auto& spr:sprite_) {
		spr.Release();
	}

	for (auto& sph : sphere_){
		sph.Release();
	}

	ReleaseModels();
	ReleaseParticles();

	Clear();
}

void DrawManager::ReleaseModels() {
	for (auto& [id, pool] : modelPools_) {
		for (auto& model : pool.models) {
			model->Release();
		}
	}

	modelPools_.clear();
}

void DrawManager::ReleaseParticles() {
	for (auto& [id, pool] : particlePools_) {
		for (auto& particle : pool.particles) {
			particle->Release();
		}
	}

	particlePools_.clear();
}

Model& DrawManager::GetModelSlot(int modelId) {
	auto& pool = modelPools_[modelId];

	if (pool.used >= pool.models.size()) {
		auto model = std::make_unique<Model>();
		model->Initialize(device_, modelId);

		pool.models.push_back(std::move(model));
	}

	return *pool.models[pool.used++];
}

Particle3D& DrawManager::GetParticleSlot(int modelId, int SpawnCount) {
	auto& pool = particlePools_[modelId];

	if (pool.used >= pool.particles.size()) {
		auto model = std::make_unique<Particle3D>();
		model->Initialize(device_, modelId,SpawnCount);

		pool.particles.push_back(std::move(model));
	}

	return *pool.particles[pool.used++];
}

void DrawManager::DrawModel(
	int modelId,
	const Transform3d& transform,
	const Vector4& color) {

	Model& model = GetModelSlot(modelId);

	if (postDrawFunc_) {
		postDrawFunc_();
	}

	model.Draw(commandList_,
		*SceneSystem::GetCamera(),
		transform, color);
}

void DrawManager::DrawParticle(int modelId, const std::vector<Transform3d>& transforms, const std::vector<Vector4>& colors, int count) {
	Particle3D& model = GetParticleSlot(modelId,count);

	if (postDrawFunc_) {
		postDrawFunc_();
	}

	model.Draw(commandList_,
		*SceneSystem::GetCamera(),
		transforms, colors,count);
}

void DrawManager::SetPostDrawFunc(std::function<void()> func) {
	postDrawFunc_ = func;
}

void DrawManager::SetCommandList(ID3D12GraphicsCommandList* commandList) {
	commandList_ = commandList; 
}
