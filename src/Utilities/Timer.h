#pragma once
#include <chrono>

class Timer
{
public:
	Timer();
	float Reset();
	float ElapsedSince();
	void Delay(float seconds);

private:
	std::chrono::time_point<std::chrono::system_clock> timeInitial;
	std::chrono::time_point<std::chrono::system_clock> timeFinal;
	std::chrono::duration<float> elapsedSeconds;
};
