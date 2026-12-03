#pragma once
#include "Keys.h"
#include <SDL.h>

class KeyListener
{
public:
	KeyListener() = default;
	void Listen();

public:
	struct keyState
	{
		bool isPressed;
		bool isHeld;
	};
	keyState Key[KEYCODES] = {};

private:
	int m_currentKey = 0;
};
