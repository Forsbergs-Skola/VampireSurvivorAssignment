#pragma once

#include "raylib.h"

class GameManager
{
private:

	GameManager();
	GameManager(const GameManager&) = delete;
	GameManager& operator=(const GameManager&) = delete;

	int score;
	int currentWave;
	int playerHealth;
	bool isGameOver;
	bool isPaused;

public:

	static GameManager& Instance()
	{
		static GameManager instance;
		return instance;
	}

	static const int SCREEN_WIDTH = 800;
	static const int SCREEN_HEIGHT = 600;
	static const int PLAYER_MAX_HEALTH = 100;

	void AddScore(int points);
	int GetScore() const { return score; }
	void ResetScore();

	void NextWave();
	int GetCurrentWave() const { return currentWave; }


	void TakeDamage(int damage);
	void HealPlayer(int healAmount);
	int GetPlayerHealth() const { return playerHealth; }
	bool IsPlayerDead() const { return playerHealth <= 0; }

	void SetPaused(bool paused) { isPaused = paused; }
	bool IsPaused() const { return isPaused; }
	void SetGameOver(bool gameOver) { isGameOver = gameOver; }
	bool IsGameOver() const { return isGameOver; }

	void ResetGame();

};