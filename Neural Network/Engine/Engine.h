#pragma once
#include "EngineKernels.h"
#include "../Data Processing/PreProcessData.h"
#include "../Data Processing/GenerateBitmap.h"

void NeuralNetwork::PreallocateMemory() {

	LinkedMemory mem = cuvaMallocLink(sets.MemoryAllocation);
	Linkp_void temp;
	// Initialize size_t values ------------------------------------------
	vars.marker_size = (sets.NeuronLayers - 1);
	vars.Variables_size = 0;
	vars.Weights_sizes = new size_t(sets.NeuronLayers - 1);
	vars.Biases_sizes = new size_t(sets.NeuronLayers - 1);


	// calculate the size of the variables array
	unsigned int sum = 0;
	for (unsigned int i = 0; i < sets.NeuronLayers - 1; i++)
		sum += sets.NeuronCount[i + 1] * (sets.NeuronCount[i] + 1);

	vars.VariableCount = sum;
	vars.Variables_size = sum;


	temp = mem.malloc(sizeof(KernelVars));
	
	vars.kvars = new KernelVars();
	vars.c_kvars = (KernelVars*)temp.h;
	vars.d_kvars = (KernelVars*)temp.d;

	vars.c_kvars->Variables = mem.malloc(vars.VariableCount * sizeof(float));
	vars.kvars->Variables = vars.c_kvars->Variables;

	vars.c_kvars->Variables_layer = mem.malloc(vars.VariableCount * sizeof(unsigned int));
	vars.kvars->Variables_layer = vars.c_kvars->Variables_layer;

	vars.c_kvars->Variables_isWB = mem.malloc(vars.VariableCount * sizeof(bool));
	vars.kvars->Variables_isWB = vars.c_kvars->Variables_isWB;

	vars.c_kvars->Gradient = mem.malloc(vars.VariableCount * sizeof(float));
	vars.kvars->Gradient = vars.c_kvars->Gradient;

	vars.c_kvars->Weights = mem.malloc((sets.NeuronLayers - 1) * sizeof(float*));
	vars.kvars->Weights.h = (float**)cuvaMallocHost((sets.NeuronLayers - 1) * sizeof(float*));
	vars.kvars->Weights.d = vars.c_kvars->Weights.h;

	vars.c_kvars->Biases = mem.malloc((sets.NeuronLayers - 1) * sizeof(float*));
	vars.kvars->Biases.h = (float**)cuvaMallocHost((sets.NeuronLayers - 1) * sizeof(float*));
	vars.kvars->Biases.d = vars.c_kvars->Biases.h;

	vars.c_kvars->Neurons = mem.malloc((sets.NeuronLayers - 1) * sizeof(float*));
	vars.kvars->Neurons.h = (float**)cuvaMallocHost((sets.NeuronLayers - 1) * sizeof(float*));
	vars.kvars->Neurons.d = vars.c_kvars->Neurons.h;

	vars.c_kvars->cuva = mem.malloc(vars.VariableCount * sizeof(CuvaRand));
	vars.kvars->cuva = vars.c_kvars->cuva;

	vars.c_kvars->Temp = mem.malloc(vars.VariableCount * sizeof(float*));
	
	vars.c_kvars->NeuronCount = mem.malloc(sets.NeuronLayers * sizeof(unsigned int));
	vars.kvars->NeuronCount = vars.c_kvars->NeuronCount;

	vars.c_kvars->Markers = mem.malloc((2 * sets.NeuronLayers - 1) * sizeof(unsigned int));
	vars.kvars->Markers = vars.c_kvars->Markers;

	for (unsigned int i = 0; i < sets.NeuronLayers; i++) {
		temp = mem.malloc(sets.TrainingImages * sets.OutputSize * sets.NeuronCount[i] * sizeof(float));
		vars.kvars->Neurons.h[i] = (float*)temp.h;
		vars.c_kvars->Neurons.h[i] = (float*)temp.d;
	}

	// find the largest value the temporary data has to be and only allocating that much
	unsigned int tmax = 0;
	unsigned int t;
	for (unsigned int i = 1; i < sets.NeuronLayers; i++) {
		t = sets.NeuronCount[i];
		if (t > tmax) tmax = t;
	}

	vars.kvars->MaxTemp = tmax;
	vars.c_kvars->MaxTemp = tmax;

	//std::cerr << "CPU: " << vars.c_kvars->Temp << "\n\n";
	for (unsigned int i = 0; i < vars.VariableCount; i++) {
		temp = mem.malloc(2 * tmax * sizeof(float));
		vars.c_kvars->Temp.h[i] = (float*)temp.d;
		//vars.kvars->Temp.h[i] = (float*)temp.h;
	}

	vars.kvars->VariableCount = vars.VariableCount;
	vars.c_kvars->VariableCount = vars.VariableCount;

	vars.memory = mem;
}

void NeuralNetwork::InitializeVariables() {

	vars.OutputImagePath += "\\";
	vars.OutputPath += "\\";
	vars.OutputVarsPath += "\\";

	vars.kvars->VariableCount = vars.VariableCount;
	vars.kvars->sets = sets;
	vars.c_kvars->sets = sets;

	unsigned int MarkerCount = 2 * sets.NeuronLayers - 1;
	vars.c_kvars->MarkerCount = MarkerCount;
	vars.kvars->MarkerCount = MarkerCount;
	vars.c_kvars->Markers.h[0] = 0;


	// aset the neuron counts buffer 
	for (unsigned int i = 0; i < sets.NeuronLayers; i++)
		vars.kvars->NeuronCount.h[i] = sets.NeuronCount[i];

	// Weights first
	for (unsigned int i = 1; i < sets.NeuronLayers; i++) {
		vars.kvars->Markers.h[i] = vars.kvars->Markers.h[i - 1] + sets.NeuronCount[i] * sets.NeuronCount[i - 1];

		// sets the Variables buffer
		for (unsigned int j = vars.kvars->Markers.h[i - 1]; j < vars.kvars->Markers.h[i]; j++) {
			vars.kvars->Variables.h[j] = 69;
			vars.kvars->Variables_layer.h[j] = i;
			vars.kvars->Variables_isWB.h[j] = wb_Weights;
		}
	}

	// then Biases
	for (unsigned int i = sets.NeuronLayers; i < MarkerCount; i++) {
		vars.kvars->Markers.h[i] = vars.kvars->Markers.h[i - 1] + sets.NeuronCount[i - sets.NeuronLayers + 1];

		// sets the Variables buffer
		for (unsigned int j = vars.kvars->Markers.h[i - 1]; j < vars.kvars->Markers.h[i]; j++) {
			vars.kvars->Variables.h[j] = 69;
			vars.kvars->Variables_layer.h[j] = i - sets.NeuronLayers + 1;
			vars.kvars->Variables_isWB.h[j] = wb_Biases;
		}
	}

	for (unsigned int i = 0; i < vars.VariableCount; i++) {
		vars.kvars->Gradient.h[i] = 0;
	}


	// Set the pointers for the Weights and Biases, and the Neurons
		// storing variables as a memory buffer just makes it easier to store them
	//LinkedMemory Variables = vars.kvars->Variables;

	for (unsigned int i = 1; i < sets.NeuronLayers; i++) {
		vars.c_kvars->Weights.h[i - 1] = vars.c_kvars->Variables.d + vars.kvars->Markers.h[i - 1];
		vars.kvars->Weights.h[i - 1] = vars.kvars->Variables.h + vars.kvars->Markers.h[i - 1];
	}

	for (unsigned int i = 1; i < sets.NeuronLayers; i++) {
		vars.c_kvars->Biases.h[i - 1] = vars.c_kvars->Variables.d + vars.kvars->Markers.h[sets.NeuronLayers + i - 2];
		vars.kvars->Biases.h[i - 1] = vars.kvars->Variables.h + vars.kvars->Markers.h[sets.NeuronLayers + i - 2];
	}

	// set block sizes for threads and blocks for the gpu kernel
	unsigned int tx = 8;
	unsigned int ty = 8;

	unsigned int nx;
	unsigned int ny;

	unsigned int split = sqrt(vars.kvars->Markers.h[MarkerCount - 1]) + 1;

	vars.c_kvars->split = split;
	vars.kvars->split = split;

	vars.threads = Dim3(tx, ty);
	vars.blocks = Dim3(split / tx + 1, split / ty + 1);

	split = sqrt(sets.TrainingImages * sets.OutputSize) + 1;

	vars.blocks_WB = Dim3(split / tx + 1, split / ty + 1);
	vars.c_kvars->split_WB = split;
	vars.kvars->split_WB = split;


	cuvaCopyToGPU(vars.memory, sets.MemoryAllocation);

	InitCuvaRand();
	
	cuvaCopyToCPU(vars.memory, sets.MemoryAllocation);

	fopen_s(&vars.OutFile, (vars.OutputPath + "OutputTable.txt").c_str(), "wb");

	if (vars.OutFile == 0) throw "File error; cannot write output table";
	
	fprintf(vars.OutFile, "Seed: %i, Call (curand) Offset: %i, Multiplier: %f\n\n", (int)sets.seed, sets.CuvarandOffset, sets.GradientMultiplier);
}

// loads MNIST and sets the input values
void NeuralNetwork::SetInitialValues() {
	PreProcessData(vars.kvars->Neurons.h[0], sets.OutputSize, sets.TrainingImages, sets.InputSize, 0, TrainingFolder, FileExtension);
	 
	cuvaCopyToGPU(vars.memory, sets.MemoryAllocation);
}


// prints an image of the final neuron layers with the given name
void NeuralNetwork::PrintOutputImage(std::string name) {
	GenerateBitmap(vars.kvars->Neurons.h[sets.NeuronLayers - 1], sets.OutputSize, sets.TrainingImages, 100, (vars.OutputImagePath + name + ".bmp").c_str());
}

// tests the neural network with the offset training data
void NeuralNetwork::TestNeuralNetwork(unsigned int i, unsigned int offset) {
	cuvaCopyToCPU(vars.memory, sets.MemoryAllocation);
	PreProcessData(vars.kvars->Neurons.h[0], sets.OutputSize, sets.TrainingImages, sets.InputSize, offset, TrainingFolder, FileExtension);
	WBMultiplication();
	cuvaCopyToCPU(vars.memory, sets.MemoryAllocation);

	Print(i);
}


// prints the table to the output file, and the images to the image output folder
void NeuralNetwork::Print(unsigned int run) {
	// print the outputs and cost
	unsigned int index = 0;
	std::FILE* bin = vars.OutFile;
	fprintf(bin, "\n\nExpected Output vs Neural Network Output: Call %i -------------------------------------------------------------- %i\n\n", run, run);
	
	float cost = 0;
	float avg;
	// prints the table
	for (unsigned int i = 0; i < sets.OutputSize; i++) {
		for (unsigned int i = 0; i < sets.OutputSize; i++) fprintf(bin, "____%i____|", i);
		fprintf(bin, " Expected: %i\n", i);
		for (unsigned int i = 0; i < sets.OutputSize; i++) fprintf(bin, "         |");
		fprintf(bin, "\n");

		for (unsigned int j = 0; j < sets.TrainingImages; j++) {
			for (unsigned int k = 0; k < sets.OutputSize; k++) {
				float a = (vars.kvars->Neurons.h[sets.NeuronLayers - 1] + index * sets.OutputSize)[k];
				avg = (a - (k == i));
				cost += avg * avg;

				fprintf(bin, " %5.1f   |", a * 100);
			}
			index++;
			fprintf(bin, "\n");
		}
		for (unsigned int i = 0; i < sets.OutputSize; i++) fprintf(bin, "         |");
		fprintf(bin, "\n");
	}

	avg = cost / (sets.TrainingImages * sets.OutputSize * sets.OutputSize);
	if (vars.MinCost > avg) {
		vars.MinCost = avg;
		vars.MinCostRun = run;
	}
	fprintf(bin, "Average Cost = %f , Min Cost: %f, Run#: %i\n", avg, vars.MinCost, vars.MinCostRun);

	std::string run_str = to_string(run);

	PrintOutputImage(run_str);


	// print weights and biases
	fclose(bin);
	bin = 0;
	fopen_s(&bin, (vars.OutputVarsPath + run_str + ".bin").c_str(), "wb");
	if (bin == 0) throw "File error; Cannot write variables file";

	fwrite((void*)&vars.VariableCount, sizeof(unsigned int), 1, bin);
	fwrite((void*)&sets.NeuronLayers, sizeof(unsigned int), 1, bin);
	fwrite((void*)sets.NeuronCount, sizeof(unsigned int), sets.NeuronLayers, bin);
	fwrite((void*)&vars.kvars->Variables.h, vars.VariableCount*sizeof(float), 1, bin);

	fclose(bin);

}


// Runs a single step of gradient descent
void NeuralNetwork::Update() {
	// Forward Pass
	WBMultiplication();

	// Backward Pass
	CalculateGradient();
	
	// Descent
	GradientDescent();
}

// Runs a single step of gradient descent, but asynchronously in the last step
void NeuralNetwork::UpdateAsync() {
	// Forward Pass
	WBMultiplication();

	// Backward Pass
	CalculateGradient();

	// Descent
	GradientDescentAsync();
}



// runs gradient descent some user defined number of times for some given initial variables (weights and biases)
void NeuralNetwork::Loop(unsigned int run) {
	// Sets Random initial value for variables
	SetRandVars();

	for (int i = 0; i < sets.GradientCallsPerRun; i++) {
		Update();
		printf("%u -> Call %u Complete:\n", run, i);
	}
	// copies to cpu at the end
	cuvaCopyToCPU(vars.memory, sets.MemoryAllocation);
}

// loop but prints after each step
void NeuralNetwork::LoopPrint(unsigned int run) {
	size_t neuron_size = sizeof(float) * sets.OutputSize * sets.OutputSize * sets.TrainingImages;

	// Sets Random initial value for variables
	SetRandVars();

	for (int i = 0; i < sets.GradientCallsPerRun; i++) {
		UpdateAsync();
		PrintOutputImage(to_string(run) + "_" + to_string(i));
		cuvaSynchronize();
		cuvaCopyToCPU(Linkp_void((void**)vars.kvars->Neurons.h[sets.NeuronLayers - 1], (void**)vars.kvars->Neurons.d[sets.NeuronLayers-1]), neuron_size);

		printf("%u -> Call %u Complete:\n", run, i);

	}
	// copies to cpu at the end
	cuvaCopyToCPU(vars.memory, sets.MemoryAllocation);
}

// runs loop, then resets with new initial conditions
void NeuralNetwork::LoopWrapper() {
	for (unsigned int i = 0; i < sets.TrainingRuns; i++) {
		if (sets.PrintAfterEachStep) {
			LoopPrint(i);
			Print(i);
		}
		else {
			Loop(i);
			Print(i);
		}
	}

	if (sets.TestNeuralNetwork)
		TestNeuralNetwork(-1,10);
}

// LoopWrapper^2
void NeuralNetwork::Start() {
	PreallocateMemory();

	InitializeVariables();

	SetInitialValues();

	LoopWrapper();
}