#pragma once
#include"DataModel/AABB.h"
#include"DataModel/Vector3.h"

class ColisionLib{


public:
	static bool IsCollision(const AABB& aabb1, const AABB& aabb2);
	static bool IsCollision(const AABB& aabb1, const Vector3& vec);


};

