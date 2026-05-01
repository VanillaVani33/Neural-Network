#pragma once
#include "../CuvaWorks/cuvaworks.h"
#include "../Engine/KernelVars.h"
// Derivative of Cost function

//__device__ inline float CostP(KernelVars* vars)

_cuvadev inline float CostP(KernelVars* vars, float* FinalLayer, float* FinalLayerDerivative, unsigned int DesiredOutputIndex) {

	float sum = 0;
	for (unsigned int i = 0; i < vars->sets.OutputSize; i++)
		sum += (FinalLayer[i] - (i == DesiredOutputIndex)) * FinalLayerDerivative[i];

	return sum;
}
