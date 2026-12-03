#include "World.h"

void World::InitializeWalls()
{
	for (size_t i = 4; i < 60; i++)
	{
		Vertices[i] = Vertices[i] * 3.0f;
	}

	for (auto& i : Walls) 
	{
		vect2f d = Vertices[i.e2] - Vertices[i.e1];
		i.length = d.Magnitude();

		d.Normalize();
		d.RotatePerp();
		i.normal = d;
	}

	for (auto& i : Sectors)
	{
		i.height *= 0.1f;
	}
}