#pragma once
#include <SDL.h>

struct pixel
{
	pixel() : R(0), G(0), B(0), A(255) {}
	pixel(uint8_t r, uint8_t g, uint8_t b);
	pixel(int integer);

	uint8_t B = 0;
	uint8_t G = 0;
	uint8_t R = 0;
	uint8_t A = 255;

	friend pixel operator*(pixel lhs, float rhs);
};

namespace COLOR
{
	const pixel BLACK(0, 0, 0);
	const pixel WHITE(255, 255, 255);
	const pixel LIGHT_GRAY(61, 61, 61);
	const pixel GRAY(122, 122, 122);
	const pixel DARK_GRAY(191, 191, 191);
	const pixel RED(255, 0, 0);
	const pixel GREEN(0, 255, 0);
	const pixel BLUE(0, 0, 255);
	const pixel YELLOW(255, 255, 0);
	const pixel PURPLE(255, 0, 255);
	const pixel SKYBLUE(0, 255, 255);
	const pixel PINK(255, 153, 205);
}