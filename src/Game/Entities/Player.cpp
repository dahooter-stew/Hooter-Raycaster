#include "Player.h"

void Player::Update(float deltaTime)
{
	verticalPosition += mVerticalVel * deltaTime;
	mVerticalVel -= 9.81f * deltaTime;
	
	if (verticalPosition < 0.0f && mVerticalVel < 0.0f)
	{
		verticalPosition = 0.0f;
		mVerticalVel = 0.0f;
	}
}

void Player::KeyListen(const KeyListener& fKeys, float deltaTime)
{
	if (fKeys.Key[KEYS::K_W].isHeld)
		position = position + (direction * mMoveSpeed * mSprint * deltaTime);
	if (fKeys.Key[KEYS::K_A].isHeld)
	{
		position.x -= direction.y * mMoveSpeed * mSprint * deltaTime;
		position.y += direction.x * mMoveSpeed * mSprint * deltaTime;
	}
	if (fKeys.Key[KEYS::K_S].isHeld)
		position = position - (direction * mMoveSpeed * mSprint * deltaTime);
	if (fKeys.Key[KEYS::K_D].isHeld)
	{
		position.x += direction.y * mMoveSpeed * mSprint * deltaTime;
		position.y -= direction.x * mMoveSpeed * mSprint * deltaTime;
	}
	if (fKeys.Key[KEYS::K_RIGHT].isHeld || fKeys.Key[KEYS::K_L].isHeld)
	{
		float oldDirX = direction.x;
		direction.x = (oldDirX * cos(-mRotSpeed * deltaTime)) - (direction.y * sin(-mRotSpeed * deltaTime));
		direction.y = (oldDirX * sin(-mRotSpeed * deltaTime)) + (direction.y * cos(-mRotSpeed * deltaTime));
    direction.Normalize();
	}
	if (fKeys.Key[KEYS::K_LEFT].isHeld || fKeys.Key[KEYS::K_H].isHeld)
	{
		float oldDirX = direction.x;
		direction.x = (oldDirX * cos(mRotSpeed * deltaTime)) - (direction.y * sin(mRotSpeed * deltaTime));
		direction.y = (oldDirX * sin(mRotSpeed * deltaTime)) + (direction.y * cos(mRotSpeed * deltaTime));
    direction.Normalize();
	}
	//if (fKeys.Key[KEYS::K_UP].isHeld)
	//	verticalPosition += 2.0f * deltaTime;
	//if (fKeys.Key[KEYS::K_DOWN].isHeld)
	//	verticalPosition -= 2.0f * deltaTime;
	if (fKeys.Key[KEYS::K_LSHIFT].isHeld)
		mSprint = 5.0f;
	else
		mSprint = 1.0f;
	if (fKeys.Key[KEYS::K_SPACE].isPressed)
		mVerticalVel = 5.0f;
}
