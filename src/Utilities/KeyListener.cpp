#include "KeyListener.h"

void KeyListener::Listen()
{
	const uint8_t* KeyStateBuffer = SDL_GetKeyboardState(nullptr);

	for (int i = 0; i < KEYCODES; i++)
	{
		m_currentKey = KeyStateBuffer[i];

		Key[i].isPressed = (m_currentKey && !Key[i].isHeld) ? true : false;
		Key[i].isHeld = (m_currentKey) ? true : false;
	}
}