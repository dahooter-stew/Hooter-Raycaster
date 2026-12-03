#pragma once
#include "Entity.h"
#include "../../Utilities/KeyListener.h"
#include "../World/World.h"

class Player : public Entity
{
public:
	void Update(float deltaTime) override;
	void KeyListen(const KeyListener& fKeys, float deltaTime);

private:
	float mMoveSpeed = 5.0f;
	float mSprint = 1.0f;
	float mRotSpeed = 4.0f;
	float mVerticalVel = 0.0f;
};
