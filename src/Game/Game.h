#pragma once
#include "../Utilities/KeyListener.h"
#include "../Utilities/LinearAlgebra.h"
#include "../Utilities/Random.h"
#include "../Utilities/Drawer.h"
#include "../Utilities/Timer.h"
#include "../Utilities/Types.h"
#include "../Utilities/Logger.h"
#include "Window.h"
#include "Renderer.h"
#include "World/World.h"
#include "Entities/Player.h"

struct MousePosition
{
	int32_t x, y;
};

class Game
{
public:
	Game(const char* title, uint16_t width, uint16_t height, uint8_t scale, bool doWrap = false);
	void StartAndRun();

private:
	void StopRun();
	void OnStart();
	void OnUpdate(float deltaTime);
	void OnRender();
	void OnExit();

private:
	//Engine Compoents
	Drawer mDrawer;
	KeyListener mKeys;
	Timer mTimer;
	Random mRandom;
	Window mWindow;
	Renderer mRenderer;
	World mWorld;

	//Screen
	uint16_t mSCREEN_WIDTH = 0;
	uint16_t mSCREEN_HEIGHT = 0;
	uint16_t mSURFACE_WIDTH = 0;
	uint16_t mSURFACE_HEIGHT = 0;
	uint8_t  mSCALE = 0;

	//Mouse
	MousePosition mousePosition;

	//Game stuffs
	SDL_Event mEvent;
	bool mRUN = true;

	Player mPlayer;
};
