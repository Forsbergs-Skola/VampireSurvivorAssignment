#pragma once
#include "GameState.h"

class GameOverState : public GameState
{

public:

	void Enter() override;
	void Exit() override;
	const char* Update(float deltaTime) override;
	void Draw() const override;
	const char* GetStateName() const override { return "GameOver"; }

};