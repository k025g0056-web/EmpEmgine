#pragma once
#include"DataModel/ParticleSet.h"
#include"DataModel/Emitter.h"
#include"DataModel/ModelData.h"
#include<vector>
#include<d3d12.h>
#include<string>
#include"appObj/Field/Base/Field.h"

class Particle{
	std::vector<ParticleSet> particle_;
	Emitter emit_;
	int count_ = 0;
	std::string name_;
	bool infenity = false;

	void GUI();
	void PositionUpdate(Field* field);
	void GeneParticle(int count);
	void Erase();
	void AllDelete();

public:
	void Initialize(int count, std::string name);

	void Update(Field* field = nullptr);

	void Draw(const int& model);
};

