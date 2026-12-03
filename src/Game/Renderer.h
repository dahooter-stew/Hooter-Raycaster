#pragma once
#include "../Utilities/LinearAlgebra.h"
#include "../Utilities/Drawer.h"
#include "../Utilities/Timer.h"
#include "World/World.h"
#include "SDL.h"
#include <vector>

struct Span
{
	int32_t topY = 0;
	int32_t bottomY = 0;
};

class Renderer
{
public:
	Renderer() = default;
	~Renderer();
	bool Init(uint16_t width, uint16_t height, uint16_t tangent, vect2f position, float verticalPosition, vect2f direction);
	void SetTangent(float tangent);
	void SetCamera(vect2f cameraPosition, float verticalPosition, vect2f cameraDirection);
	void ClearDepthBuffer();
	void DrawSectors(Drawer& fDrawer, const World& fWorld);
	void DrawFloor(Drawer& fDrawer);
	void SampleSurface(Drawer& fDrawer, int16_t x, int16_t y, float height);

private:
	std::vector<float> mDepthBuffer;
	const float mMAX_FLOAT = 3.4028235e+38f;
	std::vector<Span> mSectorSurface;

	vect2f mCameraPosition;
	float mVerticalPosition = 0.0f;
	vect2f mCameraDirection;
	vect2f mCameraEdge;

	Timer mTimer;

	uint16_t mSCREEN_WIDTH = 0;
	uint16_t mSCREEN_HEIGHT = 0;
	float mTANGENT = 0.0f;
	float mASPECT_RATIO = 0.0f;
	float mINITIAL_WALL_SCALE = 0.0f;
	float mSCREEN_FLOOR_SCALE = 0.0f;
};
