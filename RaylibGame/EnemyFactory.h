#pragma once

#include "Enemy.h"
#include "EnemyType.h"

class EnemyFactory
{
public:

	static Enemy* CreateEnemy(EnemyType type);
	static Enemy* CreateEnemyAtPosition(EnemyType type, Vector2 position);
	static EnemyType GetRandomEnemyType();
	static EnemyType GetEnemyTypeForWave(int wave);
	static void ConfigureEnemy(Enemy* enemy, EnemyType type);
};