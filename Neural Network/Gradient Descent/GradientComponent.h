#pragma once
//#include "Matrix.h"
//#include "CostP.h"
//#include "Variables.h"
//#include "BackPropogation.h"
#include "../Engine/KernelVars.h"
#include "../CuvaWorks/cuvaworks.h"
#include "BackPropogation.h"
#include "CostP.h"

// Returns the gradient vector (matrix) with respect to the given 
// variable index (represented by values VariableType, and VariableIndexX/Y)
// Variable type is a value ranging from 0 : (Layers*2 - 1)
// 0 to (Layers -1): given variable type is a weight
// Layers to (Layers*2 -1): given variable type is a Bias
// VariableIndexX/Y must both fit inside the scope of its corresponding matrix
// this is assumed to be accounted for

_cuvadev float GradientComponent(KernelVars* vars, unsigned int index) {
	float grad = 0;
	EngineSettings sets = vars->sets;

	// how much to offset the final neuron layer by
	unsigned int TrainingOffset = 0;


	float** Neurons = vars->Neurons.d;
	float* FinalLayerDerivative;
	for (unsigned int i = 0; i < sets.OutputSize; i++) {
		for (unsigned int j = 0; j < sets.TrainingImages; j++) {

			FinalLayerDerivative = BackPropogation(vars, index, TrainingOffset);
			grad += CostP(vars, Neurons[sets.NeuronLayers - 1] + TrainingOffset * sets.OutputSize, FinalLayerDerivative, i);
			TrainingOffset++;
		}
	}
	
	return grad;
}