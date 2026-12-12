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
	void GUI();
	void PositionUpdate(const Field& field);
	void GeneParticle(int count);
	void Erase();
	void AllDelete();
	bool infenity = false;

public:
	void Initialize(int count, std::string name);

	void Update(const Field& field);

	void Draw(const int& model);
};

