#include "CuvaWorks/cuvaworks.h"
#include "Engine/Engine.h"
#include "Tests/DigitTest.h"

// Change these to wherever you stored your data set
#define MNIST_digits "C:\\Programming IO\\MNIST"
#define VariableOutputPath "C:\\Programming IO\\Neural Network Output\\Variables"
#define ImagesOutputPath "C:\\Programming IO\\Neural Network Output\\Images"
#define TableOutputPath "C:\\Programming IO\\Neural Network Output"
#define FileExt ".bin"

int main() {

	printf("Cuvaworks running on %s\n\n", getCuvaTargetName());

	TrainingSettings settings;

	// program memory to allocate 
	settings.MallocMB(1024ull);

	// whether or not to print an output image after each step of gradient descent
	settings.PrintAfterEachStep = true;
	// whether or not to test the neural network afterward
	settings.TestNeuralNetwork = false;

	settings.seed = 2;
	settings.SampleSize = 2;
	settings.CuvaOffset = 0;
	settings.GradientStepsPerRun = 100;
	settings.TrainingRuns = 1;
	settings.GradientMultiplier = .1f;

	settings.SampleFolder = MNIST_digits;
	settings.FileExtension = FileExt;

	settings.VariablesPath = VariableOutputPath;
	settings.ImagesPath = ImagesOutputPath;
	settings.TablePath = TableOutputPath;

	// In this function, you can customize the parameters of the Neural Network
	NeuralNetwork neural_network = TrainDigits(settings);

	cuvaClose();
}