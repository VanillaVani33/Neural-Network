#pragma once

#include "../CuvaWorks/cuvaworks.h"
#include "../Engine/KernelVars.h"
#include "../Values/Sigma.h"
#include "../Values/Matrix.h"

// Variable Index is the index that the cost function will be differentiated with respect to
// i and j
_cuvadev inline float* BackPropogation(KernelVars* vars_p, unsigned int index, unsigned int TrainingOffset) {

	// doing this makes memory access more efficient
	KernelVars vars = *vars_p;
	EngineSettings sets = vars.sets;
	float** Weights = vars.Weights.d;
	float** Biases = vars.Biases.d;
	float** Neurons = vars.Neurons.d;

	unsigned int* NeuronCount = vars.NeuronCount.d;
	unsigned int* Markers = vars.Markers.d;
	unsigned int MarkerCount = vars.MarkerCount;

	unsigned int x, y;

	float* read = vars.Temp.d[index];
	float* write = read + vars.MaxTemp;
	float* swap;
	
	unsigned int i = vars.Variables_layer.d[index];


	if (vars.Variables_isWB.d[index] == wb_Weights) {
		//for (unsigned int k = 0; k < 2 * vars.MaxTemp; k++) read[k] = 0;
		//return read;
		// give 1d index of the weight by shifting the index to be 0 at the start of the weight (negative if before the weight)
		y = index - Markers[i - 1];
		// pulls the horizontal index (for 2d array) of the weight
		x = y % NeuronCount[i - 1];
		// pulls the vertical index (for 2d array) of the weight
		y = (y - x) / NeuronCount[i - 1];


		float t = (Neurons[i - 1] + TrainingOffset * NeuronCount[i - 1])[x] * SigP((Neurons[i] + TrainingOffset * NeuronCount[i])[y]);

		// W_i-1 * N_i-1
		for (unsigned int n = 0; n < NeuronCount[i]; n++)
			read[n] = 0;

		read[y] = t;


		float sum = 0;
		for (unsigned int j = i; j < sets.NeuronLayers - 1; j++) {
			// N*_j-1 = dW_j-2 / dv * N_j-1
			// W_j * (SigP_i * (W_j-1 * N*_j-1))
			for (unsigned int n2 = 0; n2 < NeuronCount[j + 1]; n2++) {
				sum = 0;
				for (unsigned int n1 = 0; n1 < NeuronCount[j]; n1++)
					sum += Matrix::mat(Weights[j], n2, n1, NeuronCount[j]) * read[n1];
				write[n2] = sum * SigP((Neurons[j + 1] + TrainingOffset * NeuronCount[j + 1])[n2]);
			}

			// swap read and write buffers so that 
			swap = write;
			write = read;
			read = swap;
		}

		return read;
	}

	else {
		x = index - Markers[i - 2 + sets.NeuronLayers];

		for (int n = 0; n < NeuronCount[i]; n++) {
			read[n] = 0;
		}

		read[x] = SigP((Neurons[i] + TrainingOffset * NeuronCount[i])[x]);

		float sum = 0;
		for (unsigned int j = i; j < sets.NeuronLayers - 1; j++) {
			// N*_j-1 = dW_j-2 / dv * N_j-1
			// W_j * (SigP_i * (W_j-1 * N*_j-1))
			for (unsigned int n2 = 0; n2 < NeuronCount[j + 1]; n2++) {
				sum = 0;
				for (unsigned int n1 = 0; n1 < NeuronCount[j]; n1++)
					sum += Matrix::mat(Weights[j], n2, n1, NeuronCount[j]) * read[n1];
				write[n2] = sum * SigP((Neurons[j + 1] + TrainingOffset * NeuronCount[j + 1])[n2]);
			}

			// swap read and write buffers so that 
			swap = write;
			write = read;
			read = swap;
		}

		return read;
	}
}

