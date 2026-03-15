#pragma once

#include "Enemy.h"
#include "EnemyType.h"
#include "EnemyFactory.h"
#include <vector>
#include <cmath>

class EnemyPool
{
private:
	std::vector<Enemy> pool;

public:

	EnemyPool(int size) { pool.resize(size); }

	Enemy* Spawn(EnemyType type, Vector2 position)
	{
		for (Enemy& enemy : pool)
		{
			if (!enemy.IsActive())
			{
				EnemyFactory::ConfigureEnemy(&enemy, type);
				enemy.Activate(position);
				return &enemy;
			}
		}
		return nullptr;
	}

	void UpdateAll(float deltaTime, Vector2 playerPosition)
	{
		for (Enemy& enemy : pool)
		{
			if (enemy.IsActive())
			{
				enemy.Update(deltaTime, playerPosition);
			}
		}
	}

	void DrawAll() const
	{
		for (const Enemy& enemy : pool)
		{
			if (enemy.IsActive())
			{
				enemy.Draw();
			}
		}
	}

	int GetActiveCount() const
	{
		int count = 0;
		for (const Enemy& enemy : pool)
		{
			if (enemy.IsActive())
			{
				count++;
			}
		}
		return count;
	}

	Enemy* GetActiveEnemy(int index)
	{
		int activeEnemyIndex = 0;
		for (Enemy& enemy : pool)
		{
			if (enemy.IsActive())
			{
				if (activeEnemyIndex == index)
				{
					return &enemy;
				}
				activeEnemyIndex++;
			}
		}
		return nullptr;
	}
};