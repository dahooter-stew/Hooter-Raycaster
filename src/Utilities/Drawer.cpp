#include "Drawer.h"
#include "Logger.h"

bool Drawer::Init(SDL_Surface* windowSurface, short width, short height, uint8_t scale, bool doWrap)
{
	mWIDTH = width;
	mHEIGHT = height;
	mScale = scale;
	mWrap = doWrap;

	mStretch.w = width * scale;
	mStretch.h = height * scale;

	mPixelBuffer = new unsigned int[mWIDTH * mHEIGHT];
	FillScreen(COLOR::BLACK);

	mWindowSurface = windowSurface;
	mScreenSurface = SDL_CreateRGBSurfaceFrom(mPixelBuffer, width, height, 32, 4 * width, 0, 0, 0, 0);
	
	if (!mScreenSurface) return false;
	return true;
}

void Drawer::Close()
{
	delete[] mPixelBuffer;
	mPixelBuffer = nullptr;
	SDL_FreeSurface(mScreenSurface);
	mScreenSurface = nullptr;
	mWindowSurface = nullptr;
}

void Drawer::Display()
{
	SDL_BlitScaled(mScreenSurface, nullptr, mWindowSurface, &mStretch);
}

void Drawer::FillScreen(pixel pix)
{
	int color = *(int*)&pix;
	for (int i = 0; i < mWIDTH * mHEIGHT; i++)
	{
		mPixelBuffer[i] = color;
	}
}

void Drawer::DrawPixel(int x, int y, pixel pix)
{
	switch (mWrap)
	{
	case true:
		mWrapPixel(x, y);
		break;
	case false:
		if (mOutOfBounds(x, y)) return;
		break;
	}

	mPixelBuffer[y * mWIDTH + x] = *((int*)&pix);
}

bool Drawer::mOutOfBounds(int x, int y)
{
	if (x < 0)               return true;
	else if (x > mWIDTH - 1) return true;
	if (y < 0)               return true;
	else if (y > mHEIGHT - 1) return true;

	return false;
}

void Drawer::mWrapPixel(int& x, int& y)
{
	if (x < 0)                x = ((x % mWIDTH) + mWIDTH) % mWIDTH;
	else if (x > mWIDTH - 1)  x = x % (mWIDTH);
	if (y < 0)                y = y % (mHEIGHT - 1) + mHEIGHT;
	else if (y > mHEIGHT - 1) y = y % (mHEIGHT);
}
