#pragma once
#include "../../Utilities/LinearAlgebra.h"

class Entity
{
public:
	Entity() = default;
	virtual void Update(float deltaTime) = 0;

public:
	vect2f position = { 0.0f, 0.0f };
	float verticalPosition = 0.0f;
	vect2f direction = { 0.0f, 1.0f };
};
