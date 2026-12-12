#pragma once
#include"appObj/Field/Base/Field.h"

class WindField :public Field{


public:
	void Initialize(Vec3 acceleration, AB area) override;

	void Update(Vector3& velocity, float deltaTime)override;

};

