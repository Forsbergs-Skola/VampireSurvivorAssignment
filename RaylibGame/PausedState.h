#pragma once

#include "GameState.h"

class PausedState : public GameState
{
private:
	

public:
	PausedState();
	void Enter() override;
	void Exit() override;
	const char* Update(float deltaTime) override;
	void Draw() const override;
	const char* GetStateName() const override { return "Paused"; }
};