#include "Pixels.h"

pixel::pixel(uint8_t r, uint8_t g, uint8_t b)
{
	R = r; G = g, B = b, A = 255;
}

pixel::pixel(int integer)
{
	int bits = 8;
	R = integer >> bits * 0;
	G = integer >> bits * 1;
	B = integer >> bits * 2;
	A = integer >> bits * 3;
}

pixel operator*(pixel lhs, float rhs)
{
	return pixel((uint8_t)(lhs.R * rhs), (uint8_t)(lhs.G * rhs), (uint8_t)(lhs.B * rhs));
}