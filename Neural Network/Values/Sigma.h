#pragma once

#include "../CuvaWorks/cuvaworks.h"
#include <corecrt_math.h>


_hosdev inline float Sigma(float x) {
	return 1.0f / (1.0f + exp(-x));
}
_hosdev inline float RELU(float x) {
	return (x > 0) * x;
}

_hosdev inline float SigP(float sig) {
	return sig * (1 - sig);
}
_hosdev inline float SigmaP(float x) {
	float e = exp(x);
	float e1 = e + 1;
	return e / (e1 * e1);
}
