#define NOMINMAX
#include"Vector3.h"
#include<math.h>
#include<algorithm>

//外積
Vector3 Cross(const Vector3& v1, const Vector3& v2) {
	return{ v1.y * v2.z - v1.z * v2.y,v1.z * v2.x - v1.x * v2.z,v1.x * v2.y - v1.y * v2.x };
}

//内積
float Dot(const Vector3& v1, const Vector3& v2) {
	return v1.x * v2.x + v1.y * v2.y + v1.z * v2.z;
}

//長さ
float Length(const Vector3& v) {
	return sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
}

//正規化
Vector3 Normalize(const Vector3& v) {
	float length = sqrtf(v.x * v.x + v.y * v.y + v.z * v.z);
	Vector3 answer;
	if (length == 0.0f) {
		return { 0.0f,0.0f,0.0f };
	} else {
		answer.x = v.x / length;
		answer.y = v.y / length;
		answer.z = v.z / length;
		return answer;
	}
}

Vector3 Clamp(const Vector3& vec, float min,float  max) {
	Vector3 vector;
	vector.x = std::clamp(vec.x, min, max);
	vector.y = std::clamp(vec.y, min, max);
	vector.z = std::clamp(vec.z, min, max);
	return vector;
}

Vector3 ReturnAllOne() { 
	return { 1.0f,1.0f,1.0f };
}

Vector3 ToVec3(const Vector4& vec) {
	return { vec.x,vec.y,vec.z };
}

Vector3 ToVec3Sprite(const Vector4& vec) {
	return { vec.x,vec.y,-1.0f };
}

Vector3 operator+(const Vector3& vec1, const Vector3& vec2){
	return {
		vec1.x + vec2.x,
		vec1.y + vec2.y,
		vec1.z + vec2.z,
	};
}

Vector3 operator-(const Vector3& vec1, const Vector3& vec2) {
	return {
		vec1.x - vec2.x,
		vec1.y - vec2.y,
		vec1.z - vec2.z,
	};
}

Vector3 operator*(const Vector3& vec1, const Vector3& vec2) {
	return {
		vec1.x * vec2.x,
		vec1.y * vec2.y,
		vec1.z * vec2.z,
	};
}

Vector3 operator/(const Vector3& vec1, const Vector3& vec2) {
	return {
		vec1.x / vec2.x,
		vec1.y / vec2.y,
		vec1.z / vec2.z,
	};
}

Vector3& operator+=(Vector3& vec1, const Vector3& vec2) {
	vec1.x += vec2.x;
	vec1.y += vec2.y;
	vec1.z += vec2.z;
	return vec1;
}

Vector3& operator-=(Vector3& vec1, const Vector3& vec2) {
	vec1.x -= vec2.x;
	vec1.y -= vec2.y;
	vec1.z -= vec2.z;
	return vec1;
}

Vector3& operator*=(Vector3& vec1, const Vector3& vec2) {
	vec1.x *= vec2.x;
	vec1.y *= vec2.y;
	vec1.z *= vec2.z;
	return vec1;
}

Vector3& operator/=(Vector3& vec1, const Vector3& vec2) {
	vec1.x /= vec2.x;
	vec1.y /= vec2.y;
	vec1.z /= vec2.z;
	return vec1;
}

bool operator==(const Vector3& vec1, const Vector3& vec2) {
	return{
		(vec1.x == vec2.x) && (vec1.y == vec2.y) && (vec1.z == vec2.z)
	};
}

bool operator&&(const Vector3& vec1, const Vector3& vec2) {
	return{
		(vec1.x && vec2.x) && (vec1.y && vec2.y) && (vec1.z && vec2.z)
	};
}

bool operator<=(const Vector3& vec1, const Vector3& vec2) {
	return{
		(vec1.x <= vec2.x) && (vec1.y <= vec2.y) && (vec1.z <= vec2.z)
	};
}

bool operator>=(const Vector3& vec1, const Vector3& vec2) {
	return{
		(vec1.x >= vec2.x) && (vec1.y >= vec2.y) && (vec1.z >= vec2.z)
	};
}

bool operator<(const Vector3& vec1, const Vector3& vec2) {
	return{
		(vec1.x < vec2.x) && (vec1.y < vec2.y) && (vec1.z < vec2.z)
	};
}

bool operator>(const Vector3& vec1, const Vector3& vec2) {
	return{
		(vec1.x > vec2.x) && (vec1.y > vec2.y) && (vec1.z > vec2.z)
	};
}

Vector3 operator*(float scalar, const Vector3& v) {
	return {
		v.x * scalar,
		v.y * scalar,
		v.z * scalar,
	};
}

Vector3 operator*(const Vector3& v, float scalar) {
	return {
		v.x * scalar,
		v.y * scalar,
		v.z * scalar,
	};
}

Vector3 operator/(float scalar, const Vector3& v) {
	return {
		v.x / scalar,
		v.y / scalar,
		v.z / scalar,
	};
}

Vector3 operator/(const Vector3& v, float scalar) {
	return {
		v.x / scalar,
		v.y / scalar,
		v.z / scalar,
	};
}

Vector3& operator*=(Vector3& v, float scalar) {
	v.x *= scalar;
	v.y *= scalar;
	v.z *= scalar;
	return v;
}