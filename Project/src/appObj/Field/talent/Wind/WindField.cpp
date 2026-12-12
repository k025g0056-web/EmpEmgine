#include "WindField.h"

void WindField::Initialize(Vec3 acceleration, AB area) {
	Field::Initialize(acceleration, area);
}

void WindField::Update(Vector3& velocity, float deltaTime) {
	velocity += acceleration_ * deltaTime;
}