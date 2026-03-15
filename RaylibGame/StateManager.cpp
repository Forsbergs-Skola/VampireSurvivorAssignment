#include "StateManager.h"
#include "MenuState.h"
#include "PlayingState.h"
#include "GameOverState.h"
#include "PausedState.h"
#include <cstring> 

StateManager::StateManager()
	: currentState(nullptr)
	, nextState(nullptr)
{
	AddState("Menu", new MenuState());
	AddState("Playing", new PlayingState());
	AddState("GameOver", new GameOverState());
	AddState("Paused", new PausedState());
	ChangeState("Menu");
}

StateManager::~StateManager()
{

	for (auto& pair : states)
	{
		delete pair.second;
	}

	states.clear();
}

void StateManager::AddState(const std::string& name, GameState* state)
{
	states[name] = state;
}

void StateManager::ChangeState(const std::string& stateName)
{
	auto it = states.find(stateName);
	if (it != states.end())
	{
		nextState = it->second;

	}

}

void StateManager::Update(float deltaTime)
{

	if (nextState != currentState)
	{
		if (currentState != nullptr)
		{
			currentState->Exit();

		}
		currentState = nextState;

		if (currentState != nullptr)
		{
			currentState->Enter();
		}
	}

	if (currentState != nullptr)
	{
		const char* nextStateName = currentState->Update(deltaTime);
		if (nextStateName != nullptr && strlen(nextStateName) > 0)
		{
			ChangeState(nextStateName);


		}
	}
}

void StateManager::Draw()
{
	if (currentState != nullptr)
	{

		currentState->Draw();
	}


}