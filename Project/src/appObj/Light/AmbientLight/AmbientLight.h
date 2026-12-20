#pragma once
#include"DataModel/Vector4.h"

struct AmbientLight{
	Vector4 color;
	float intensity;
	float padding[3];
};