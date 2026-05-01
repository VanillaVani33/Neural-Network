#pragma once
//#include "intdiv.h"

inline char* uint2byte(int a) {
	// max poewr of 16
	//int max = 3;
	//int p = 256;
	// 4 bytes are returned

	char* out = new char[4];

	int bit;

	bit = a & 0xFF;
	out[0] = char(bit);

	bit = (a & (0xFF << 8)) >> 8;
	out[1] = char(bit);

	bit = (a & (0xFF << 16)) >> 16;
	out[2] = char(bit);

	bit = (a & (0xFF << 24)) >> 24;
	out[3] = char(bit);

	return out;
	/*
	for (int i = 0; i < length; i++) {
		int bit = (a & (0xFF << (i << 3))) >> (i << 3);

		out[i] = char(bit);
	}
	int length = 4;
	char* out = new char[length];

	for (int i = 0; i < length; i++) {
		int bit = (a & (0xFF << (i << 3))) >> (i << 3);

		out[i] = char(bit);
	}
	return out;
	*/
}