#include "PlayingState.h"
#include "GameManager.h"
#include "EnemyFactory.h"
#include "Bullet.h"
#include "Enemy.h"
#include <cmath>

PlayingState::PlayingState()
    : enemyPool(50)
    , spawnTimer(0.0f)
    , spawnInterval(2.0f)
	, gameTimer(0.0f)
{
}

void PlayingState::Enter()
{
    Player::Instance().Reset();
    spawnTimer = 0.0f;
	gameTimer = 0.0f;
}

void PlayingState::Exit()
{
}

const char* PlayingState::Update(float deltaTime)
{
	GameManager& gameManager = GameManager::Instance();

    if (IsKeyPressed(KEY_ESCAPE))
    {
        return "Paused";
	}

    if (gameManager.IsGameOver())
    {
        return "GameOver";
	}

	Player::Instance().Update(deltaTime);
    BulletPool::GetInstance().UpdateAll(deltaTime);
	enemyPool.UpdateAll(deltaTime, Player::Instance().GetPosition());
	CollisionCheck();

	spawnTimer += deltaTime;
	gameTimer += deltaTime;

    if (spawnTimer >= spawnInterval)
    {
        spawnTimer = 0.0f;
        
		Vector2 spawnPosition;

		int side = GetRandomValue(0, 3);

        if (side == 0)
        {
			spawnPosition = { (float)GetRandomValue(0, GameManager::SCREEN_WIDTH), -20.0f };
		}
        else if (side == 1)
        {
			spawnPosition = { (float)GameManager::SCREEN_WIDTH, (float)GetRandomValue(0, GameManager::SCREEN_HEIGHT) };
		}
        else if (side == 2)
        {
			spawnPosition = { (float)GetRandomValue(0, GameManager::SCREEN_WIDTH), (float)GameManager::SCREEN_HEIGHT };
		}
        else
        {
			spawnPosition = { -20.0f, (float)GetRandomValue(0, GameManager::SCREEN_HEIGHT) };
		}

		EnemyType type = EnemyFactory::GetRandomEnemyType();
		enemyPool.Spawn(type, spawnPosition);

    }
    return "";
}

void PlayingState::Draw() const
{
	ClearBackground(BLACK);

	Player::Instance().Draw();

	BulletPool::GetInstance().DrawAll();

	enemyPool.DrawAll();

	GameManager& gameManager = GameManager::Instance();

	char scoreText[50];
	sprintf_s(scoreText, "Score: %d", gameManager.GetScore());
	DrawText(scoreText, 10, 10, 20, WHITE);

	char healthText[50];
	sprintf_s(healthText, "Health: %d", gameManager.GetPlayerHealth());
	DrawText(healthText, 10, 40, 20, WHITE);

	char waveText[50];
	sprintf_s(waveText, "Wave: %d", gameManager.GetCurrentWave());
	DrawText(waveText, 10, 70, 20, WHITE);

	char timeText[50];
	int minutes = (int)(gameTimer / 60);
	int seconds = (int)(gameTimer) % 60;
	sprintf_s(timeText, "Time: %02d:%02d", minutes, seconds);
	DrawText(timeText, 10, 100, 20, WHITE);
}

void PlayingState::CollisionCheck()
{
	BulletPool& bullets = BulletPool::GetInstance();
	Player& player = Player::Instance();
	GameManager& gameManager = GameManager::Instance();

	for (int i = 0; i < bullets.GetActiveCount(); i++)
	{
		Bullet* bullet = bullets.GetActiveBullet(i);
		if (bullet == nullptr || !bullet->IsActive())
			continue;

		Vector2 bulletPos = bullet->GetPosition();
		float bulletRadius = bullet->GetRadius();
		for (int j = 0; j < enemyPool.GetActiveCount(); j++)
		{
			Enemy* enemy = enemyPool.GetActiveEnemy(j);
			if (enemy == nullptr || !enemy->IsActive())
				continue;

			Vector2 enemyPos = enemy->GetPosition();
			float enemySize = enemy->GetSize();

			float dx = bulletPos.x - enemyPos.x;
			float dy = bulletPos.y - enemyPos.y;
			float distance = sqrtf(dx * dx + dy * dy);

			if (distance < (bulletRadius + enemySize))
			{
				enemy->TakeDamage(20);
				bullet->Deactivate();
				break;
			}
		}
	}
	Vector2 playerPos = player.GetPosition();
	float playerSize = 30.0f; 

	for (int i = 0; i < enemyPool.GetActiveCount(); i++)
	{
		Enemy* enemy = enemyPool.GetActiveEnemy(i);
		if (enemy == nullptr || !enemy->IsActive())
		{
			continue;
		}


		Vector2 enemyPos = enemy->GetPosition();

		float enemySize = enemy->GetSize();
		float dx = playerPos.x - enemyPos.x;
		float dy = playerPos.y - enemyPos.y;
		float distance = sqrtf(dx * dx + dy * dy);

		if (distance < (playerSize + enemySize))
		{
			

			gameManager.TakeDamage(enemy->GetDamage());
			enemy->Deactivate();
		}
	}
}