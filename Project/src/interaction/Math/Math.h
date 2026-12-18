#pragma once
#include<functional>

class Math{
public:
	float pi();
	float sin(const float& theta);
	float cos(const float& theta);
	float tan(const float& theta);
	float cot(const float& theta);
	float sec(const float& theta);
	float cosec(const float& theta);
	float logₓ(const float& value, const float& x);
	float absolute(const float& value);
	float sigma(const int& start, const int& end, const std::function<float(float)>& func);
	float Combinations(const int& vertical, const int& beside);
};

