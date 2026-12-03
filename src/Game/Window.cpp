#include "Window.h"

bool Window::Init(const char* title, uint16_t width, uint16_t height)
{
	if (SDL_Init(SDL_INIT_VIDEO) < 0)
	{
		return false;
	}

	mWindow = SDL_CreateWindow(title, SDL_WINDOWPOS_UNDEFINED, SDL_WINDOWPOS_UNDEFINED, width, height, SDL_WINDOW_SHOWN);
	if (mWindow == nullptr)
	{
		return false;
	}

	mWindowSurface = SDL_GetWindowSurface(mWindow);
	if (mWindowSurface == nullptr)
	{
		return false;
	}

	return true;
}

void Window::Close()
{
	SDL_DestroyWindow(mWindow);
	// SDL_FreeSurface(mWindowSurface);
	mWindow = nullptr;
	mWindowSurface = nullptr;
}

void Window::Update()
{
	SDL_UpdateWindowSurface(mWindow);
}

void Window::SetWindowText(const char* text)
{
	SDL_SetWindowTitle(mWindow, text);
}

SDL_Surface* Window::GetSurface()
{
	return mWindowSurface;
}

SDL_Window* Window::GetWindow()
{
	return mWindow;;
}
