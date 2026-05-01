#pragma once
// settings used for a test
struct TrainingSettings {
public:
	// random seed
	unsigned long long seed = 0ull;

	// how many steps of gradient descent to run per run
	unsigned int GradientStepsPerRun = 1u;

	// how many Training runs to do. each run has a new random starting point.
	unsigned int TrainingRuns = 1;

	// Gradient Step Size
	float GradientMultiplier = 1;

	// Offsets the seed by this many calls
	unsigned int CuvaOffset = 0;

	// sample size for training data. this many images for each output
	unsigned int SampleSize = 1;

	// whether or not to print images after each gradient step
	bool PrintAfterEachStep = false;

	// whether to test the neural network
	bool TestNeuralNetwork = false;

	// how much memory the neural network is allowed to use. make sure its enough !!!!
	size_t memory_alloc = 1024ull * 1024ull;

	// where all the training data is being stored
	std::string SampleFolder;

	// file extension of the training datas
	std::string FileExtension;

	// Output file path for table
	std::string TablePath;

	// Output file path for images
	std::string ImagesPath;

	// Output file path for variables
	std::string VariablesPath;


	// sets memory allocation to "alloc" bytes
	void MallocB(size_t alloc) {
		memory_alloc = alloc;
	}
	// sets memory allocation to "alloc" kilobytes
	void MallocKB(size_t alloc) {
		memory_alloc = alloc << 10;
	}
	// sets memory allocation to "alloc" megabytes
	void MallocMB(size_t alloc) {
		memory_alloc = alloc << 20;
	}
	// sets memory allocation to "alloc" gigabytes
	void MallocGB(size_t alloc) {
		memory_alloc = alloc << 30;
	}

};
