#include "PausedState.h"
#include "GameManager.h"
#include "PlayingState.h"
#include "raylib.h"

PausedState::PausedState()
{
}

void PausedState::Enter()
{
	GameManager::Instance().SetPaused(true);
}

void PausedState::Exit()
{


	GameManager::Instance().SetPaused(false);
}

const char* PausedState::Update(float deltaTime)
{
	if (IsKeyPressed(KEY_ESCAPE) || IsKeyPressed(KEY_P))
	{
		return "Playing";
	}
	if (IsKeyPressed(KEY_M))
	{
		return "Menu";
	}
	return "";
}

void PausedState::Draw() const
{

	DrawRectangle(0, 0, GameManager::SCREEN_WIDTH, GameManager::SCREEN_HEIGHT,
		Color{ 0, 0, 0, 180 }); 

	const char* pausedText = "PAUSED";
	int fontSize = 60;
	int textWidth = MeasureText(pausedText, fontSize);
	int x = (GameManager::SCREEN_WIDTH - textWidth) / 2;
	int y = GameManager::SCREEN_HEIGHT / 2 - 100;

	DrawText(pausedText, x, y, fontSize, YELLOW);
	const char* resumeText = "Press ESC or P to Resume";
	const char* menuText = "Press M to Return to Menu";

	int smallFontSize = 20;
	int resumeWidth = MeasureText(resumeText, smallFontSize);
	int menuWidth = MeasureText(menuText, smallFontSize);

	DrawText(resumeText, (GameManager::SCREEN_WIDTH - resumeWidth) / 2, y + 100, smallFontSize, WHITE);
	DrawText(menuText, (GameManager::SCREEN_WIDTH - menuWidth) / 2, y + 130, smallFontSize, WHITE);



	GameManager& game = GameManager::Instance();
	const char* scoreText = TextFormat("Score: %d", game.GetScore());
	const char* healthText = TextFormat("Health: %d", game.GetPlayerHealth());
	const char* waveText = TextFormat("Wave: %d", game.GetCurrentWave());

	DrawText(scoreText, 10, 10, 20, WHITE);
	DrawText(healthText, 10, 35, 20, RED);
	DrawText(waveText, 10, 60, 20, YELLOW);
}