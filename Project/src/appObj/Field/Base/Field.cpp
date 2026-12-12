#include "Field.h"

void Field::Initialize(Vec3 acceleration, AB area) {
	acceleration_ = acceleration;
	area_ = area;
}

void Field::Update(Vector3& velocity, float deltaTime) {
	(void)velocity, deltaTime;
}