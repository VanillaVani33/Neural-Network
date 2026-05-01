#pragma once
#include "EngineSettings.h"
#include "Variables.h"


class NeuralNetwork {
private:
	EngineSettings sets;
	EngineVars vars;

	bool SafeStart;
	std::string TrainingFolder;
	std::string FileExtension;

public:
	NeuralNetwork(EngineSettings settings) {
		sets = settings;
		vars = EngineVars();
	}

	void Start();

	void SetTrainingFolder(std::string Folder, std::string fileExtension) {
		TrainingFolder = Folder;
		FileExtension = fileExtension;
	}
	void SetOutputPath(std::string table, std::string images, std::string variables) {
		vars.OutputPath = table;
		vars.OutputImagePath = images;
		vars.OutputVarsPath = variables;
	}

private:
	// Start-up functions
	void PreallocateMemory();
	void InitializeVariables();
	void SetInitialValues();

	// Looping functions
	void Print(unsigned int run);
	void PrintOutputImage(std::string name);
	void TestNeuralNetwork(unsigned int i, unsigned int offset);
	void Update();
	void UpdateAsync();
	void Loop(unsigned int run);
	void LoopPrint(unsigned int run);
	void LoopWrapper();

	// Kernels ran using cuvaworks ------------------------------

	void InitCuvaRandAsync();
	void InitCuvaRand();

	void SetRandVarsAsync();
	void SetRandVars();

	void WBMultiplicationAsync();
	void WBMultiplication();

	void CalculateGradientAsync();
	void CalculateGradient();

	void GradientDescentAsync();
	void GradientDescent();
};