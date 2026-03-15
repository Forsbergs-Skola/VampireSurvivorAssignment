
#include <cstdlib>
#include "PlayingState.h"
#include "GameManager.h"
#include "Player.h"
#include "EnemyFactory.h" 

Enemy* EnemyFactory::CreateEnemy(EnemyType type)
{
	Enemy* enemy = new Enemy();
	ConfigureEnemy(enemy, type);
	return enemy;
}

Enemy* EnemyFactory::CreateEnemyAtPosition(EnemyType type, Vector2 position)
{
	Enemy* enemy = CreateEnemy(type);
	enemy->Activate(position);
	return enemy;
}

void EnemyFactory::ConfigureEnemy(Enemy* enemy, EnemyType type)
{
	switch (type)
	{
	case EnemyType::CREEPER:
		enemy->SetStats(80.0f, 15.0f, 50, 5, 10, GREEN);
		break;
	case EnemyType::TANK:
		enemy->SetStats(40.0f, 30.0f, 200, 20, 50, BLUE);
		break;
	case EnemyType::MANIAC:
		enemy->SetStats(130.0f, 10.0f, 30, 10, 20, PURPLE);
		break;
	default:
		break;
	}
}

EnemyType EnemyFactory::GetRandomEnemyType()
{
	int random = GetRandomValue(0, 100);

	if (random < 50)
	{
		return EnemyType::CREEPER;
	}
	else if (random < 80)
	{
		return EnemyType::TANK;
	}
	else
	{
		return EnemyType::MANIAC;
	}
}

EnemyType EnemyFactory::GetEnemyTypeForWave(int wave)
{
	int random = GetRandomValue(0, 100);

	if (wave <= 3)
	{
		return EnemyType::CREEPER;
	}

	if (wave <= 6)
	{
		return random < 70 ? EnemyType::CREEPER : EnemyType::TANK;
	}

	if (wave <= 9)
	{
		if (random < 50)
			return EnemyType::CREEPER;
		else if (random < 80)
			return EnemyType::TANK;
		else
			return EnemyType::MANIAC;
	}
}