#include "Timer.h"
#include <SDL.h>

Timer::Timer()
{
	timeInitial = std::chrono::system_clock::now();
	timeFinal = std::chrono::system_clock::now();
	elapsedSeconds = timeFinal - timeInitial;
}

float Timer::Reset()
{
	timeFinal = std::chrono::system_clock::now();
	elapsedSeconds = timeFinal - timeInitial;
	timeInitial = timeFinal;

	return elapsedSeconds.count();
}

float Timer::ElapsedSince()
{
	timeFinal = std::chrono::system_clock::now();
	elapsedSeconds = timeFinal - timeInitial;

	return elapsedSeconds.count();
}

void Timer::Delay(float seconds)
{
  SDL_Delay((int)(seconds * 1000.0f));
}
