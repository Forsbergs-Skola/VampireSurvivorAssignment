#include "MenuState.h"
#include "GameManager.h"

MenuState::MenuState()
{
}

void MenuState::Enter()
{
	GameManager::Instance().ResetGame();
}

void MenuState::Exit()
{
}

const char* MenuState::Update(float deltaTime)
{
	if (IsKeyPressed(KEY_SPACE))
	{
		return "Playing";
	}

	if (IsKeyPressed(KEY_ESCAPE))
	{
		return "ExitState";
	}

	return "";
}

void MenuState::Draw() const
{
	ClearBackground(DARKBLUE);
	DrawText("DA HORDE GAME!", 200, 100, 60, WHITE);
	DrawText("Press SPACE to Start", 200, 200, 20, WHITE);
	DrawText("Press ESCAPE to Exit", 200, 250, 20, WHITE);
}

