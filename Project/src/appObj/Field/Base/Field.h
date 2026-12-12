#pragma once
#include"DataModel/Vector3.h"
#include"DataModel/AABB.h"

class Field{
protected:
	using Vec3 = const Vector3&;
	using AB = const AABB&;
	Vector3 acceleration_;
	AABB area_;

public:
	void Initialize(Vec3 acceleration,AB area);

	void Update(Vector3& velocity,float deltaTime);

	Vector3 GetAcceleration() const{ return acceleration_; }
	AABB GetArea() const { return area_; }
};

