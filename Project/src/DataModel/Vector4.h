#pragma once

struct Vector4{
	float x;
	float y;
	float z;
	float w;
};

Vector4 operator*(float scalar, const Vector4& vec);
Vector4 operator*(const Vector4& vec, const float& other);
Vector4 operator/(const Vector4& vec, const float& other);