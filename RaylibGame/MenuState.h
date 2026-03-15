#pragma once

#include "GameState.h"

class MenuState : public GameState
{

public:

	MenuState();

public:

	void Enter() override;
	void Exit() override;
	const char* Update(float deltaTime) override;
	void Draw() const override;
	const char* GetStateName() const override { return "Menu"; }
};