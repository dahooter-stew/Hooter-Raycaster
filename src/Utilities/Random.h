#pragma once
#include <stdlib.h>
#include <ctime>

class Random
{
public:
	Random();
	int Int(int upperBound);
	int Int(int lowerBound, int upperBound);
	float Float(float upperBound = 1);
	float Float(float lowerBound, float upperBound);
};

