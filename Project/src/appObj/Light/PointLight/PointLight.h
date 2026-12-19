#pragma once
#include"DataModel/Vector4.h"
#include"DataModel/Vector3.h"

struct PointLight{
	Vector4 color;
	Vector3 position;
	float intensity;
	float radius;
	float decay;
	float padding[2];
};