#pragma once
#include"DataModel/Vector4.h"
#include"DataModel/Vector3.h"

struct SpotLight{
	Vector4 color;
	Vector3 position;
	float intensity;
	Vector3 direction;
	float distance;
	float decay;
	float cosAngle;
	float cosFallofset;
	float padding[2];
};