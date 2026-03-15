#include "GameOverState.h"
#include "GameManager.h"

void GameOverState::Enter() {}
void GameOverState::Exit() {}

const char* GameOverState::Update(float deltaTime)
{
	if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_ENTER))
	{
		return "Menu";
	}
	return "";
}

void GameOverState::Draw() const
{
	ClearBackground(RED);
	GameManager& game = GameManager::Instance();
	DrawText("GAME OVER", 300, 250, 60, WHITE);
	DrawText(TextFormat("Final Score: %d", game.GetScore()), 300, 350, 30, WHITE);
	DrawText("Press SPACE to return to menu", 300, 450, 20, YELLOW);
}