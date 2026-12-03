#include "Random.h"

Random::Random()
{
	srand(time(NULL));
}

int Random::Int(int upperBound)
{
	return rand() % upperBound;
}

int Random::Int(int lowerBound, int upperBound)
{
	return lowerBound + (rand() % (upperBound - lowerBound + 1));
}

float Random::Float(float upperBound)
{
	return (float)rand() / (float)RAND_MAX * upperBound;
}

float Random::Float(float lowerBound, float upperBound)
{
	return lowerBound + ((float)rand() / (float)RAND_MAX * (upperBound - lowerBound + 1.0f));
}