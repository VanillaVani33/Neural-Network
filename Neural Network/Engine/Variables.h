#pragma once
#include "KernelVars.h"

struct EngineVars {
public:

	// blocks to use for gradient descent
	Dim3 blocks;
	Dim3 threads;

	// blocks to use for weights and biases multiplicaiton
	Dim3 blocks_WB;
	
	// host variable stores data thats used entirely on cpu
	// device variable stores data meant to be copied to the device, but cant be copied with c_kvars
	KernelVars* kvars;
	// host variable stores data to be copied directly to the device 
	// device variable stores data only to be used on device
	KernelVars* c_kvars;
	// just gets data directly copied from c_vars
	KernelVars* d_kvars;

	/* Copy diagram for kvars, 
	naturally, there may be some overlap between copy pointers, 
	eg. single pointers are equally valued in c_kvars.h and kvars.h
		  kvars.h      kvars.d
 		     |        /  |
		     |		|/_	 |
			 \/          \/
		c_kvars.d --> c_kvars.h
	*/


	//KernelVars* kvars;
	//Linkp<KernelVars*> c_kvars;

	LinkedMemory memory;



	size_t marker_size;
	// sizes of the arrays but without the sizeof(float) included
	size_t Variables_size;
	// sizes of the arrays but without the sizeof(float) included
	size_t* Weights_sizes;
	// sizes of the arrays but without the sizeof(float) included
	size_t* Biases_sizes;

	unsigned int VariableCount;






	float MinCost = 1e38f;
	unsigned int MinCostRun = -1;


	// path where output table is stored
	std::string OutputPath;
	// path where output images are stored
	std::string OutputImagePath;
	// path where output variable data is stored
	std::string OutputVarsPath;


	// file used to output table
	std::FILE* OutFile = 0;

	EngineVars() {}

};