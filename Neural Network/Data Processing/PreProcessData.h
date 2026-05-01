#pragma once
#include <string>
#include "int2char.h"
#include "ReadFile.h"

using namespace std;
// Processes training data file and stores its (processed) contents into the Images pointer
inline void PreProcessData(float* Images, const int OutputSize,
	const unsigned int SampleSize, const unsigned int num_elements, unsigned int training_offset, string SampleFolder, string file_extension) {

	string file_name;
	string subfolder;
	string bs = "\\";

	unsigned int offset = 0;

	for (int i = 0; i < OutputSize; i++) {
		// move to subfolder
		subfolder = SampleFolder + bs + int2char(i) + bs;
		for (int j = 0; j < SampleSize; j++) {
			//printf("%i -> %i, %i\n", offset / num_elements, j, i);
			// move to specific file
			file_name = subfolder + int2char(j + training_offset) + file_extension;
			ReadFile(Images + offset, file_name, num_elements);
			offset += num_elements;
		}
		printf("%i . ", i);
	}
	printf("\n");
}