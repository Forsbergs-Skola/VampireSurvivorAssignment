#include "BulletPool.h"

BulletPool::BulletPool(int size) : poolSize(size)
{
	pool.resize(poolSize);
}

Bullet* BulletPool::Spawn(Vector2 position, Vector2 direction, float speed)
{
	for (int i = 0; i < poolSize; i++)
	{
		if (!pool[i].IsActive())
		{
			pool[i].Activate(position, direction, speed);
			return &pool[i];
		}
	}

	return nullptr;
}

void BulletPool::UpdateAll(float deltaTime)
{
	for (int i = 0; i < poolSize; i++)
	{
		if (pool[i].IsActive())
		{
			pool[i].Update(deltaTime);
		}
	}
}

void BulletPool::DrawAll() const
{
	for (int i = 0; i < poolSize; i++)
	{
		if (pool[i].IsActive())
		{
			pool[i].Draw();
		}
	}
}

int BulletPool::GetActiveCount() const
{
	int count = 0;
	for (int i = 0; i < poolSize; i++)
	{
		if (pool[i].IsActive())
		{
			count++;
		}
	}
	return count;
}

int BulletPool::GetActiveBulletCount() const
{
	return GetActiveCount();
}

Bullet* BulletPool::GetActiveBullet(int index)
{
	int activeIndex = 0;
	for (int i = 0; i < poolSize; i++)
	{
		if (pool[i].IsActive())
		{
			if (activeIndex == index)
			{
				return &pool[i];
			}

			activeIndex++;
		}
	}

	return nullptr;
}