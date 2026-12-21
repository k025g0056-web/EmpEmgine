#pragma once
#include"Vector3.h"
#include<algorithm>

struct AABB {
	Vector3 min;//!<最小値
	Vector3 max;//!<最大値

	AABB operator=(const AABB& other) {
		return {
			min = other.min,
			max = other.max
		};
	}
};