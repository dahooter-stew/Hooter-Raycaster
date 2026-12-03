#pragma once
#include "SDL.h"

class Window
{
public:
	Window() = default;
	bool Init(const char* title, uint16_t width, uint16_t height);
	void Close();
	void Update();
	void SetWindowText(const char* text);
	SDL_Surface* GetSurface();
	SDL_Window* GetWindow();

private:
	SDL_Window* mWindow = nullptr;
	SDL_Surface* mWindowSurface = nullptr;
};