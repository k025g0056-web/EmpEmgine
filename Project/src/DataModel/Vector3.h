#pragma once
#include"Vector4.h"

struct Vector3 {
	float x;
	float y;
	float z;

	Vector3& operator=(const Vector3& other){
		x = other.x;
		y = other.y;
		z = other.z;
		return *this;
	}
};

float Dot(const Vector3& v1, const Vector3& v2);
float Length(const Vector3& v);
Vector3 Normalize(const Vector3& v);
Vector3 Cross(const Vector3& v1, const Vector3& v2);
Vector3 ReturnAllOne();
Vector3 Clamp(const Vector3& vec, float min, float max);
Vector3 ToVec3(const Vector4& vec);
Vector3 ToVec3Sprite(const Vector4& vec);

Vector3 operator+(const Vector3& vec1,const Vector3& vec2);
Vector3 operator-(const Vector3& vec1, const Vector3& vec2);
Vector3 operator*(const Vector3& vec1, const Vector3& vec2);
Vector3 operator/(const Vector3& vec1, const Vector3& vec2);
Vector3& operator+=(Vector3& vec1, const Vector3& vec2);
Vector3& operator-=(Vector3& vec1, const Vector3& vec2);
Vector3& operator*=(Vector3& vec1, const Vector3& vec2);
Vector3& operator/=(Vector3& vec1, const Vector3& vec2);

bool operator==(const Vector3& vec1, const Vector3& vec2);
bool operator&&(const Vector3& vec1, const Vector3& vec2);
bool operator<=(const Vector3& vec1, const Vector3& vec2);
bool operator>=(const Vector3& vec1, const Vector3& vec2);
bool operator<(const Vector3& vec1, const Vector3& vec2);
bool operator>(const Vector3& vec1, const Vector3& vec2);

Vector3 operator*(float scalar, const Vector3& v);
Vector3 operator*(const Vector3& v, float scalar);
Vector3 operator/(float scalar, const Vector3& v);
Vector3 operator/(const Vector3& v, float scalar);
Vector3& operator*=(Vector3& v, float scalar);