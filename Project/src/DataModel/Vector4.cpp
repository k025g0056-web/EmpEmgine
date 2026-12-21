#include"Vector4.h"

Vector4 operator*(const Vector4& vec,const float& scalar){
	return {
		vec.x * scalar,
		vec.y * scalar,
		vec.z * scalar,
		vec.w * scalar
	};
}

Vector4 operator/(const Vector4& vec,const float& scalar) {
	return {
		vec.x / scalar,
		vec.y / scalar,
		vec.z / scalar,
		vec.w / scalar
	};
}

Vector4 operator*(float scalar, const Vector4& vec) {
	return {
		vec.x * scalar,
		vec.y * scalar,
		vec.z * scalar,
		vec.w * scalar
	};
}
