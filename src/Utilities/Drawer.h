#pragma once
#include "Pixels.h"
#include "LinearAlgebra.h"

class Drawer
{
public:
	Drawer() = default;
	bool Init(SDL_Surface* windowSurface, short width, short height, uint8_t scale, bool doWrap = false);
	void Close();
	void Display();
	void FillScreen(pixel pix);
	void DrawPixel(int x, int y, pixel pix);

private:
	SDL_Surface* mScreenSurface = nullptr;
	SDL_Surface* mWindowSurface = nullptr;
	uint32_t* mPixelBuffer = nullptr;

	uint16_t mWIDTH = 0;
	uint16_t mHEIGHT = 0;
	bool mWrap = 0;
	uint8_t mScale = 0;
	SDL_Rect mStretch = { 0, 0, 0, 0 };

private:
	bool mOutOfBounds(int x, int y);
	void mWrapPixel(int& x, int& y);
};