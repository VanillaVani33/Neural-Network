#pragma once
#include "EngineType.h"
#include "../Values/Matrix.h"
#include "../Gradient Descent/GradientComponent.h"



// generates a specific seed for a thread with the given index
_cuvadev unsigned long long SeedGenerator(unsigned long long seed, unsigned long long index) {
	unsigned long long offset = seed << 40;
	return (index << 20) + offset;
}

_global void cuva_InitCuvaRand(KernelID id, void** args) {
	getKernelID(&id);
	KernelVars* vars = (KernelVars*)args;

	unsigned int index = id.i + vars->split * id.j;
	if (index >= vars->VariableCount) return;

	initCuvarand(SeedGenerator(vars->sets.seed, index), 0, 0, &vars->cuva.d[index]);

	for (unsigned int k = 0; k < vars->sets.CuvarandOffset; k++) uniCuvarand(&vars->cuva.d[index]);
}


_global void cuva_SetRandVars(KernelID id, void** args) {
	getKernelID(&id);
	KernelVars* vars = (KernelVars*)args;

	unsigned int index = id.i + vars->split * id.j;

	if (index >= vars->VariableCount) return;

	vars->Variables.d[index] = uniCuvarand(&vars->cuva.d[index], vars->sets.cuvaLower, vars->sets.cuvaUpper);
}

_global void cuva_WBMultiplication(KernelID id, void** args) {
	getKernelID(&id);
	KernelVars* vars = (KernelVars*)args;

	unsigned int i0 = id.i;
	unsigned int j0 = id.j;
	//unsigned int index = i0 + vars->split * j0;
	EngineSettings sets = vars->sets;

	// since the thread blocks arent multiples of 8, this thread may be 
	// out of bounds. if so, return
	unsigned int index = i0 + vars->split_WB * j0;
	if (index >= sets.OutputSize * sets.TrainingImages) return;


	unsigned int j = index % sets.TrainingImages;
	unsigned int i = (index - j) / sets.TrainingImages;

	float** Weights = vars->Weights.d;
	float** Biases = vars->Biases.d;
	float** Neurons = vars->Neurons.d;
	unsigned int* NeuronCount = vars->NeuronCount.d;



	// how much to offset the neurons buffer to account 
	// for what training image or sample is being used
	unsigned int offset_1, offset_2;
	offset_1 = index * NeuronCount[0];

	for (unsigned int k = 1; k < sets.NeuronLayers; k++) {
		offset_2 = index * NeuronCount[k];
	
		Matrix::Mul(Neurons[k - 1] + offset_1, Neurons[k] + offset_2, Weights[k - 1], Biases[k - 1], NeuronCount[k - 1], NeuronCount[k]);
		offset_1 = offset_2;
	}
}

_global void cuva_CalculateGradient(KernelID id, void** args) {
	getKernelID(&id);
	KernelVars* vars = (KernelVars*)args;

	unsigned int index = id.i + vars->split * id.j;

	if (index >= vars->VariableCount) return;

	vars->Gradient.d[index] = GradientComponent(vars, index);
	return;
}

_global void cuva_GradientDescent(KernelID id, void** args) {
	getKernelID(&id);
	KernelVars* vars = (KernelVars*)args;

	unsigned int index = id.i + vars->split * id.j;

	if (index >= vars->VariableCount) return;
	vars->Variables.d[index] -= vars->Gradient.d[index] * vars->sets.GradientMultiplier;
}



void NeuralNetwork::InitCuvaRandAsync() {
	DispatchKernelAsync(vars.blocks, vars.threads, cuva_InitCuvaRand, (void**)vars.d_kvars);
}

void NeuralNetwork::InitCuvaRand() {
	InitCuvaRandAsync();
	cuvaSynchronize();
}

void NeuralNetwork::SetRandVarsAsync() {
	DispatchKernelAsync(vars.blocks, vars.threads, cuva_SetRandVars, (void**)vars.d_kvars);
}

void NeuralNetwork::SetRandVars() {
	SetRandVarsAsync();
	cuvaSynchronize();
}

void NeuralNetwork::WBMultiplicationAsync() {
	DispatchKernelAsync(vars.blocks, vars.threads, cuva_WBMultiplication, (void**)vars.d_kvars);
}

void NeuralNetwork::WBMultiplication() {
	WBMultiplicationAsync();
	cuvaSynchronize();
}


void NeuralNetwork::CalculateGradientAsync() {
	DispatchKernelAsync(vars.blocks, vars.threads, cuva_CalculateGradient, (void**)vars.d_kvars);
}

void NeuralNetwork::CalculateGradient() {
	CalculateGradientAsync();
	cuvaSynchronize();
}

void NeuralNetwork::GradientDescentAsync() {
	DispatchKernelAsync(vars.blocks, vars.threads, cuva_GradientDescent, (void**)vars.d_kvars);
}

void NeuralNetwork::GradientDescent() {
	GradientDescentAsync();
	cuvaSynchronize();
}