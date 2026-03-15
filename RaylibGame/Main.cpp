#include "raylib.h"
#include "StateManager.h"

int main()
{
	const int screenWidth = 1920;
	const int screenHeight = 1080;

	InitWindow(screenWidth, screenHeight, "My First Raylib Game");
	SetTargetFPS(60);

	StateManager stateManager;

	while (!WindowShouldClose())
	{
		float deltaTime = GetFrameTime();

		stateManager.Update(deltaTime);

		BeginDrawing();

		stateManager.Draw();

		EndDrawing();
	}


	CloseWindow();

	return 0;
}