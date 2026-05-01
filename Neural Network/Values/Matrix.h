#pragma once
#include "Sigma.h"




// indexed by mat[j,i] where 0<=j<height and 0<=i<width
namespace Matrix {


	_cuvadev inline static void Mul(float* N1, float* N2, float* Weights, float* Biases, unsigned int n1, unsigned int n2) {
		float sum;
		for (unsigned int cj = 0; cj < n2; cj++) {
			sum = 0;
			for (unsigned int k = 0; k < n1; k++) 
				sum += (Weights + n1 * cj)[k] * N1[k];

			N2[cj] = Sigma(Biases[cj] + sum);
		}
	}

	_cuvadev inline static void MulRELU(float* N1, float* N2, float* Weights, float* Biases, unsigned int n1, unsigned int n2) {
		float sum;
		for (unsigned int cj = 0; cj < n2; cj++) {
			sum = 0;
			for (unsigned int k = 0; k < n1; k++) 
				sum += (Weights + n1 * cj)[k] * N1[k];
			N2[cj] = Sigma(Biases[cj] + sum);
		}
	}







	// pointer stuff not matrix objects ---------------------------------------------------
	// 
	// indexes the data as if it were a matrix
	_cuvadev inline static float& mat(float* data, unsigned int j, unsigned int i, unsigned int width) {
		return (data + j * width)[i];
	}
	// indexes the data as if it were a matrix, width and height necessary though since this call is static
	_cuvadev inline static float* mat(float* data, unsigned int j, unsigned int width) {
		return (data + j * width);
	}
};
