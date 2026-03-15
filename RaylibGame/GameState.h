#pragma once

#include "raylib.h"

class GameState
{

public:

	virtual ~GameState() = default;

	virtual void Enter() = 0;
	virtual void Exit() = 0;
	virtual const char* Update(float deltaTime) = 0;
	virtual void Draw() const = 0;
	virtual const char* GetStateName() const = 0;

};