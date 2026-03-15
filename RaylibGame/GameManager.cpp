#include "GameManager.h"
#include <algorithm>

GameManager::GameManager()

	: score(0),
		currentWave(0),
		playerHealth(PLAYER_MAX_HEALTH),
		isGameOver(false),
		isPaused(false)
{
}

void GameManager::AddScore(int points)
{
	score += points;
}

void GameManager::ResetScore()
{
	score = 0;
}

void GameManager::NextWave()
{
	currentWave++;
}

void GameManager::TakeDamage(int damage)
{
	playerHealth -= damage;
	if(playerHealth <= 0)
	{
		playerHealth = 0;
		isGameOver = true;
	}
}

void GameManager::HealPlayer(int healAmount)
{
	playerHealth += healAmount;
	if (playerHealth > PLAYER_MAX_HEALTH)
	{
		playerHealth = PLAYER_MAX_HEALTH;
	}
}

void GameManager::ResetGame()
{
	score = 0;
	isGameOver = false;
	playerHealth = PLAYER_MAX_HEALTH;
	currentWave = 1;
	isPaused = false;
}