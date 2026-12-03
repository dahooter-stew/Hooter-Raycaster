#include "Game.h"

Game::Game(const char* title, uint16_t width, uint16_t height, uint8_t scale, bool doWrap) 
	: 
	mSCREEN_WIDTH(width * scale),
	mSCREEN_HEIGHT(height * scale),
	mSURFACE_WIDTH(width), 
	mSURFACE_HEIGHT(height), 
	mSCALE(scale)
{
	if (!mWindow.Init(title, mSCREEN_WIDTH, mSCREEN_HEIGHT))
	{
		// LOG::Log("Window Init Failed" + std::string(SDL_GetError()));
	}
	if (!mDrawer.Init(mWindow.GetSurface(), mSURFACE_WIDTH, mSURFACE_HEIGHT, scale, doWrap))
	{
		// LOG::Log("Drawer Init Failed" + std::string(SDL_GetError()));
	}

	OnStart();
}

void Game::StartAndRun()
{
	while (mRUN)
	{
		while (SDL_PollEvent(&mEvent))
		{
			if (mEvent.type == SDL_QUIT)
			{
				StopRun();
				return;
			}
		}

		SDL_GetMouseState(&mousePosition.x, &mousePosition.y);
		mousePosition.x /= mSCALE;
		mousePosition.y /= mSCALE;

		mKeys.Listen();
		OnUpdate(mTimer.Reset());

		mDrawer.FillScreen(COLOR::BLACK);
		OnRender();

		mDrawer.Display();
		mWindow.Update();
	}

	OnExit();
	mDrawer.Close();
	mWindow.Close();
	SDL_Quit();

	return;
}
void Game::StopRun()
{
	mRUN = false;
}

void Game::OnStart()
{
	mPlayer.position = vect2f(0.0f, -2.0f);
	mPlayer.direction = vect2f(0.0f, 1.0f);

	mRenderer.Init(mSURFACE_WIDTH, mSURFACE_HEIGHT, 1.0f, mPlayer.position, mPlayer.verticalPosition, mPlayer.direction);
	mWorld.InitializeWalls();

	//mTimer.Delay(10.0f);
}

void Game::OnUpdate(float deltaTime)
{
	mPlayer.KeyListen(mKeys, deltaTime);
	mPlayer.Update(deltaTime);

	// LOG::Clear();
	// std::cout << std::to_string((int)(1.0f / deltaTime)) << "   " << '\n';
	// std::cout << "pX: " << mPlayer.position.x << " pY: " << mPlayer.position.y << '\n';
	// std::cout << "Vertical Position: " << 2.0f *  mPlayer.verticalPosition << '\n';
	// std::cout << "dX: " << mPlayer.direction.x << " dY: " << mPlayer.direction.y << '\n';
}

void Game::OnRender()
{
	mRenderer.ClearDepthBuffer();
	mRenderer.SetCamera(mPlayer.position, mPlayer.verticalPosition, mPlayer.direction);
	mRenderer.DrawFloor(mDrawer);
	mRenderer.DrawSectors(mDrawer, mWorld);
}

void Game::OnExit()
{
}
