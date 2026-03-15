#pragma once

#include "GameState.h"
#include <string>
#include <unordered_map>

class StateManager
{

private:

	std::unordered_map<std::string, GameState*> states;
	GameState* currentState;
	GameState* nextState;

public:

	StateManager();
	~StateManager();

	void AddState(const std::string& name, GameState* state);
	void ChangeState(const std::string& stateName);
	void Update(float deltaTime);
	void Draw();

	GameState* GetCurrentState() const { return currentState; }
};