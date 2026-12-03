#include "Renderer.h"
#include "../Utilities/Logger.h"
#include "../Utilities/Timer.h"

static const float intensity = 225.0f;

//CHECKPOINT AAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAAa

Renderer::~Renderer()
{

}

bool Renderer::Init(uint16_t width, uint16_t height, float tangent, vect2f position, float verticalPosition, vect2f direction)
{
	mSCREEN_WIDTH = width;
	mSCREEN_HEIGHT = height;
	mTANGENT = tangent;
	mCameraPosition = position;
	mVerticalPosition = verticalPosition;
	mCameraDirection = direction;
	mCameraEdge = vect2f(direction.y * tangent, -direction.x * tangent);

	mASPECT_RATIO = (float)height / (float)width;
	mSCREEN_FLOOR_SCALE = 2.0f * tangent * mASPECT_RATIO;
	mINITIAL_WALL_SCALE = (float)mSCREEN_WIDTH / ((float)mSCREEN_HEIGHT * mTANGENT) * 0.25f;

	//LOG::Log(std::to_string(mINITIAL_WALL_SCALE));

	mDepthBuffer.resize(mSCREEN_WIDTH * mSCREEN_HEIGHT);
	mSectorSurface.resize(mSCREEN_WIDTH);

	return false;
}

void Renderer::SetTangent(float tangent)
{
	mTANGENT = tangent;

	mCameraEdge = vect2f(mCameraDirection.y * tangent, -mCameraDirection.x * tangent);
	mSCREEN_FLOOR_SCALE = 2.0f * mTANGENT * mASPECT_RATIO;
}

void Renderer::SetCamera(vect2f cameraPosition, float verticalPosition, vect2f cameraDirection)
{
	mCameraPosition = cameraPosition;
	mVerticalPosition = verticalPosition;
	mCameraDirection = cameraDirection;
	mCameraEdge = vect2f(mCameraDirection.y * mTANGENT, -mCameraDirection.x * mTANGENT);
}

void Renderer::ClearDepthBuffer()
{
	for (size_t i = 0; i < mSCREEN_WIDTH * mSCREEN_HEIGHT; i++)
		mDepthBuffer.at(i) = mMAX_FLOAT;
}

//this is dogshit
void Renderer::DrawSectors(Drawer& fDrawer, const World& fWorld)
{
	for (size_t sI = 0; sI < fWorld.Sectors.size(); sI++)
	{
		for (auto& i : mSectorSurface)
		{
			i = {(int32_t)(mSCREEN_HEIGHT - 1), (int32_t)(mSCREEN_HEIGHT - 1)};
		}
		int32_t startX = 0;
		int32_t endX = 0;
		bool isSectorHit = false;

		// Fire a ray through every pixel of the screen's width
		for (int32_t x = 0; x < mSCREEN_WIDTH; x++)
		{
			float camSegment = (2.0f * x / (float)mSCREEN_WIDTH) - 1.0f; // normalize screen x coordinates to -1 to +1

			vect2f ray = mCameraPosition + mCameraDirection + (mCameraEdge * camSegment);

			// Iterate through every wall within current sector
			for (size_t wallIndex = fWorld.Sectors[sI].startIndex; wallIndex < fWorld.Sectors[sI].endIndex + 1; wallIndex++)
			{
				//Intersection calculation
			    //the value of t and u signify if a ray is colliding with a sector
				float t, u;
				{
					vect2f a1 = ray;
					vect2f a2 = mCameraPosition;
					vect2f b1 = fWorld.Vertices[fWorld.Walls[wallIndex].e1];
					vect2f b2 = fWorld.Vertices[fWorld.Walls[wallIndex].e2];

					//Line segment to Line segment intersection formula
					float denominator = 1.0f / ((a1.x - a2.x) * (b1.y - b2.y) - (a1.y - a2.y) * (b1.x - b2.x)); //TODO: divide by 0 check
					t = ((a1.x - b1.x) * (b1.y - b2.y) - (a1.y - b1.y) * (b1.x - b2.x)) * denominator;
					u = ((a1.x - a2.x) * (a1.y - b1.y) - (a1.y - a2.y) * (a1.x - b1.x)) * denominator;
				}

				//if t is less than or equal to 1 and u is greater than -1 and less than 0 then current ray is intersectiing a wall
				if (u < -1.0f || u > 0.0f || t > 1.0f)
					continue; //skip if otherwise
				
				if (!isSectorHit) 
				{
					isSectorHit = true;
					startX = x;
				}
				endX = x;

				vect2f lineSegment = fWorld.Vertices[fWorld.Walls[wallIndex].e2] - fWorld.Vertices[fWorld.Walls[wallIndex].e1];
				vect2f intersection = fWorld.Vertices[fWorld.Walls[wallIndex].e1] - (lineSegment * u);  // calculate intersection point in world space

				vect2f d = intersection - mCameraPosition;                                              // get difference between intersection point and player position
				//float dz = (fWorld.Sectors[sI].height + fWorld.Sectors[sI].verticalPosition) * mINITIAL_WALL_SCALE - mVerticalPosition;
				vect2f cameraRay = ray - mCameraPosition;                                               // to be used to get the distance between the intersection point and player 
				                                                                                        // get a smaller vector of the current ray 
				float perpendicularDistance = d.Magnitude() / cameraRay.Magnitude();					// 1 divided by the length of this vector gives the sin of the ray 
        if (perpendicularDistance < 0.01f)
          continue;
				                                                                                         
				int lineHeight = fWorld.Sectors[sI].height * 2.0f * mINITIAL_WALL_SCALE * mSCREEN_HEIGHT / perpendicularDistance;
				int offset = mSCREEN_HEIGHT * 2.0f * (-mVerticalPosition + fWorld.Sectors[sI].verticalPosition * mINITIAL_WALL_SCALE + 
							(fWorld.Sectors[sI].height * mINITIAL_WALL_SCALE - 1.0f) * 0.5f) / perpendicularDistance;
				int startY = (mSCREEN_HEIGHT - lineHeight) * 0.5f - offset;
				int endY = (mSCREEN_HEIGHT + lineHeight) * 0.5f - offset;

				cameraRay.Normalize();
				float luminance = intensity / (d.x * d.x + d.y * d.y);
				if (luminance > 1.0f) luminance = 1.0f;
				luminance *= fabs(DotProduct(cameraRay, fWorld.Walls[wallIndex].normal));

				if (startY < 0)     		startY = 0;
				if (endY >= mSCREEN_HEIGHT) endY = mSCREEN_HEIGHT - 1;

        float dist = sqrtf(d.x * d.x + d.y * d.y);
				for (int y = startY + 1; y <= endY; y++)
				{
					if (dist < mDepthBuffer.at(y * mSCREEN_WIDTH + x))
						mDepthBuffer.at(y * mSCREEN_WIDTH + x) = dist;
					else 
            continue;

					fDrawer.DrawPixel(x, y, COLOR::GREEN * luminance);
				}

				if (mVerticalPosition * 2.0f + 1.0f < (fWorld.Sectors[sI].verticalPosition + fWorld.Sectors[sI].height) * mINITIAL_WALL_SCALE * 2.0f)
					continue;
			
				if (mSectorSurface.at(x).topY == mSCREEN_HEIGHT - 1)
					mSectorSurface.at(x).topY = startY;
				else
				{
					if (startY < mSectorSurface.at(x).topY)
					{
						mSectorSurface.at(x).bottomY = mSectorSurface.at(x).topY;
						mSectorSurface.at(x).topY = startY;
					}
					else
						mSectorSurface.at(x).bottomY = startY;
				}
			}
		}

		if (mVerticalPosition * 2.0f + 1.0f < (fWorld.Sectors[sI].verticalPosition + fWorld.Sectors[sI].height) * mINITIAL_WALL_SCALE * 2.0f)
			continue;

		for (int32_t x = startX; x < endX + 1; x++)
		{
			if (mSectorSurface.at(x).topY > mSCREEN_HEIGHT - 1 ||
				mSectorSurface.at(x).bottomY < 0) continue;
			for (int32_t y = mSectorSurface.at(x).topY; y < mSectorSurface.at(x).bottomY + 1; y++)
			{
				if (y > mSCREEN_HEIGHT - 1 || y < 0 || y < mSCREEN_HEIGHT / 2) continue;
				SampleSurface(fDrawer, x, y, fWorld.Sectors[sI].height + fWorld.Sectors[sI].verticalPosition);
			}
		}
	}
}

void Renderer::DrawFloor(Drawer& fDrawer)
{
	int32_t yo = mSCREEN_HEIGHT / 2;
	int32_t xo = mSCREEN_WIDTH  / 2;
	for (int32_t y = 1; y < yo; y++)
	{
		for (int32_t x = -xo; x < xo; x++)
		{
			float moveVert = 1.0f + mVerticalPosition * 2.0f;
			float fx = (float)x / (float)y * moveVert * mSCREEN_FLOOR_SCALE;
			float fy = (float)mSCREEN_HEIGHT / (float)y * moveVert;

			float rx = fx * mCameraDirection.x - fy * mCameraDirection.y - mCameraPosition.y;
			float ry = fx * mCameraDirection.y + fy * mCameraDirection.x + mCameraPosition.x;

			float dx = ry - mCameraPosition.x;
			float dy = -rx - mCameraPosition.y;

			vect2f bBoxTL(-12.0f, -9.0f);
			vect2f bBoxBR(-9.0f, -12.0f);

			float luminance = intensity / (dx * dx + dy * dy);
			if (luminance > 1.0f) 
        luminance = 1.0f;

			if (rx >= -bBoxTL.y && rx <= -bBoxBR.y && ry >= bBoxTL.x && ry <= bBoxBR.x)
				fDrawer.DrawPixel(x + xo, y + yo, COLOR::RED * luminance);
			//else if ((int)abs(rx) == 0 || (int)abs(ry) == 0)
			//{
			//	fDrawer.DrawPixel(x + xo, y + yo, COLOR::PINK * luminance);
			//}
			else if ((int)abs(rx) % 2 == (int)abs(ry) % 2)
				fDrawer.DrawPixel(x + xo, y + yo, COLOR::PURPLE * luminance);
			else
				fDrawer.DrawPixel(x + xo, y + yo, COLOR::BLACK * luminance);
		}
	}
}

void Renderer::SampleSurface(Drawer& fDrawer, int16_t x, int16_t y, float height)
{
	int16_t yo = mSCREEN_HEIGHT / 2;
	int16_t xo = mSCREEN_WIDTH / 2;

	x -= xo;
	y -= yo;

  if (y == 0)
    return;

	float moveVert = (0.5f + mVerticalPosition - height * mINITIAL_WALL_SCALE) * 2.0f;
	float fx = (float)x / (float)y * moveVert * mSCREEN_FLOOR_SCALE;
	float fy = (float)mSCREEN_HEIGHT / (float)y * moveVert;

	float off = 2.f;

	float rx = fx * mCameraDirection.x - fy * mCameraDirection.y - mCameraPosition.y;
	float ry = fx * mCameraDirection.y + fy * mCameraDirection.x + mCameraPosition.x;

	float dx = ry - mCameraPosition.x;
	float dy = -rx - mCameraPosition.y;
	float dz = height - mVerticalPosition;

	float dist = sqrtf(dx * dx + dy * dy);
  if (dist < 0.01f)
    return;
	if (dist < mDepthBuffer.at((y + yo) * mSCREEN_WIDTH + (x + xo)))
		mDepthBuffer.at((y + yo) * mSCREEN_WIDTH + (x + xo)) = dist;
	else 
    return;

	float luminance = intensity / (dist * dist);
	if (luminance > 1.0f) 
    luminance = 1.0f;

	//fDrawer.DrawPixel(x + xo, y + yo, COLOR::GREEN * luminance);
	if ((int)abs(rx) % 2 == (int)abs(ry) % 2)
		fDrawer.DrawPixel(x + xo, y + yo, COLOR::PURPLE * luminance);
	else
		fDrawer.DrawPixel(x + xo, y + yo, COLOR::BLACK * luminance);
	if(ry > -15.75f && ry < -15.25f && -rx > -9.75f && -rx < -9.25f)
		fDrawer.DrawPixel(x + xo, y + yo, COLOR::RED * luminance);
}
