#pragma once
#include <fstream>

inline void ReadFile(float* Image, std::string file_name, unsigned int num_elements) {
	std::FILE* bin = 0;
	fopen_s(&bin, file_name.c_str(), "r");
	if (bin == 0) throw "File error; cannot read training data";
	fread((void*)Image, sizeof(float), num_elements, bin);
	fclose(bin);
}