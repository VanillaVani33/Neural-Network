#pragma once
#include "../Engine/Engine.h"
#include "../Engine/EngineSettings.h"
#include "../Engine/TrainingSettings.h"


// Here you can customize the parameters of the Neural Network
inline NeuralNetwork TrainDigits(TrainingSettings test) {

	size_t memory_mb = 1024;
	unsigned int hidden_layers = 2;
	unsigned int height = 28;
	unsigned int width = 28;
	unsigned int output = 10;

	float rand_lower = -2;
	float rand_upper =  2;


	// Neural Network settings
	EngineSettings settings = EngineSettings(hidden_layers);
	settings.SetMemoryAllocation(test.memory_alloc);

	settings.SetInputSize(width * height);
	settings.SetOutputSize(output);
	settings.SetHiddenLayerSizes(16, 16);


	settings.TrainingImages = test.SampleSize;
	settings.GradientMultiplier = test.GradientMultiplier;
	settings.GradientCallsPerRun = test.GradientStepsPerRun;
	settings.seed = test.seed;
	settings.SetRandomBounds(rand_lower, rand_upper);
	settings.TrainingRuns = test.TrainingRuns;
	settings.CuvarandOffset = test.CuvaOffset;

	settings.PrintAfterEachStep = test.PrintAfterEachStep;
	settings.TestNeuralNetwork = test.TestNeuralNetwork;


	NeuralNetwork neural_network = NeuralNetwork(settings);
	neural_network.SetTrainingFolder(test.SampleFolder, test.FileExtension);
	neural_network.SetOutputPath(test.TablePath, test.ImagesPath, test.VariablesPath);

	neural_network.Start();

	return neural_network;
}