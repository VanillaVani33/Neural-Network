#pragma once
#include "../CuvaWorks/cuvaworks.h"
#include "../CuvaWorks/cuvarand.h"
#include "../Engine/EngineSettings.h"

#define wb_Weights false
#define wb_Biases true


// varibales used by the Cuda Kernel (gpu)
struct KernelVars {
public:
	EngineSettings sets;

	// all weights and biases
	Linkp<float*> Variables;
	// stores which layer each variable is in 
	Linkp<unsigned int*> Variables_layer;
	// stores whether each variable is a weight or a bias
	Linkp<bool*> Variables_isWB;

	// Gradient of Variables
	Linkp<float*> Gradient;

	// Stores pointers to the weights data in the Variables pointer
	Linkp<float**> Weights;
	// Stores pointers to the biases data in the Variables pointer
	Linkp<float**> Biases;
	// Stores pointers to the Neuron data in the Variables Pointer
	Linkp<float**> Neurons;

	// Stores pointers to all the temp arrays (temporary memory) for each thread
	Linkp<float**> Temp;

	unsigned int MarkerCount;
	unsigned int VariableCount;
	Linkp<unsigned int*> NeuronCount;
	Linkp<unsigned int*> Markers;

	// index that marks the start of the bias variables
	unsigned int Weight_Bias_index;

	Linkp<CuvaRand*> cuva;

	unsigned int split;
	unsigned int split_WB;

	// largest length the temp array needs to be. This size is allocated once for every thread
	unsigned int MaxTemp;

	KernelVars() {}
};