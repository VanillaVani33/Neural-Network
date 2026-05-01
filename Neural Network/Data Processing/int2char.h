#pragma once
#include <string>
using namespace std;

inline string int2char(int v) {
	if (v == 0) return "0";

	int sign = (v >= 0) ? 1 : -1;
	string val = "";
	v *= sign;
	int mod = 10;
	int digit;

	int sub = v;

	while (sub != 0) {
		digit = sub % mod;
		val = char(digit + 48) + val;

		sub = (sub - digit) / mod;
	}
	val = ((sign > 0) ? "" : "-") + val;
	return val;
};