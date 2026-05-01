#pragma once
#include "../Values/Vec3.h"



inline bool isin(float a, float b, float x) {
	return (a <= x) * (x < b);
}

// converts a value between 0 and 1 to a color
_hosdev inline Vec3 float2color(float x) {
	float r = isin(0.f, .5f, x) + (isin(.5f, 1.f, x) + (x == 1)) * (2 - 2 * x);
	float g = isin(0.f, .5f, x) * 2 * x + isin(.5, 1, x) + (x == 1);

	return Vec3(255.f * r, 255.f * g, 0);
}	