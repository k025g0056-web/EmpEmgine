#include "Math.h"
#include<cmath>
#include<numbers>

float Math::pi() {
	return std::numbers::pi_v<float>;
}

float Math::sin(const float& theta) {
	return std::sinf(theta);
}

float Math::cos(const float& theta) {
	return std::cosf(theta);
}

float Math::tan(const float& theta) {
	return std::tanf(theta);
}

float Math::cot(const float& theta) {
	return 1.0f/std::tanf(theta);
}

float Math::sec(const float& theta) {
	return 1.0f / std::cosf(theta);
}

float Math::cosec(const float& theta) {
	return 1.0f / std::sinf(theta);
}

float Math::logₓ(const float& value, const float& x) {
	return std::log(value) / std::log(x);
}

float Math::absolute(const float& value) {
	return std::fabsf(value);
}

float Math::sigma(const int& start, const int& end, const std::function<float(float)>& func) {
	float answer = 0.0f;
	for (int i = start; i <= end; ++i) {
		answer += func(static_cast<float>(i));
	}

	return answer;
}

float Math::Combinations(const int& vertical, const int& beside) {
	float molecule = 1;
	float denominator = 1;
	for (int i = vertical; i > vertical - beside; i--) {
		molecule *= static_cast<float>(i);
	}

	for (int i = 1; i <= beside; i++) {
		denominator *= static_cast<float>(i);
	}

	return molecule / denominator;
}