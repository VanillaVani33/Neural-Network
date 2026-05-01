#pragma once
#include <cstdarg>


struct EngineSettings {
public:
	// max memory to allocate, will allocate less if less is needed
	size_t MemoryAllocation = 0;

	// height of the input of the neural network
	//unsigned int image_height = 28;
	// width of the input of the neural network
	//unsigned int image_width = 28;
	unsigned int InputSize = 0;
	// Total number of neuron layers (including initial and final layers)
	unsigned int NeuronLayers = 2;
	// size of the output
	unsigned int OutputSize = 10;
	// sizes of all layers (size of Neuron layers)
	unsigned int* NeuronCount = 0;

	// How many images to train off of for each output
	unsigned int TrainingImages = 1;

	unsigned int GradientCallsPerRun = 10;
	// how many runs with different seeds to use
	unsigned int TrainingRuns = 1;
	// how many times to offset the curand call
	unsigned int CuvarandOffset = 0;

	float GradientMultiplier = .5f;

	unsigned long long seed = 1;

	// bottom range for random values
	float cuvaLower = -.5f;
	// top range for random values
	float cuvaUpper = .5f;


	bool PrintAfterEachStep = false;
	bool TestNeuralNetwork = false;


	EngineSettings() {};
	// Number of hidden layers
	EngineSettings(unsigned int hidden_layers) {
		NeuronLayers = hidden_layers + 2;
		NeuronCount = new unsigned int[hidden_layers + 2];
	};

	void SetInputSize(unsigned int inputSize) {
		//image_height = height;
		//image_width = width;
		InputSize = inputSize;

		NeuronCount[0] = InputSize;
	}

	void SetOutputSize(unsigned int output) {
		OutputSize = output;
		NeuronCount[NeuronLayers - 1] = output;
	}

	void SetHiddenLayerSizes(...) {
		va_list args;
		va_start(args, NeuronLayers - 1);

		for (int i = 1; i < NeuronLayers - 1; i++) {
			NeuronCount[i] = va_arg(args, unsigned int);
		}
	}

	void SetRandomBounds(float bottom, float top) {
		cuvaLower = bottom;
		cuvaUpper = top;
	}

	void SetMemoryAllocation(size_t memory_alloc) {
		MemoryAllocation = memory_alloc;
	}

	void SetMemoryAllocationKB(size_t memory_alloc) {
		MemoryAllocation = memory_alloc << 10;
	}

	void SetMemoryAllocationMB(size_t memory_alloc) {
		MemoryAllocation = memory_alloc << 20;
	}

	void SetMemoryAllocationGB(size_t memory_alloc) {
		MemoryAllocation = memory_alloc << 30;
	}
};