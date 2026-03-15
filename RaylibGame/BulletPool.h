#pragma once
#include "Bullet.h"
#include <vector>

class BulletPool
{

private:

	BulletPool(int size = 100);
	BulletPool(const BulletPool&) = delete;
	BulletPool& operator=(const BulletPool&) = delete;

	std::vector<Bullet> pool;
	int poolSize;

public:

	static BulletPool& GetInstance()
	{
		static BulletPool instance(100);
		return instance;
	}

	Bullet* Spawn(Vector2 position, Vector2 direction, float speed);

	void UpdateAll(float deltaTime);
	void DrawAll() const;

	int GetActiveCount() const;
	int GetPoolSize() const { return poolSize; }

	Bullet* GetActiveBullet(int index);
	int GetActiveBulletCount() const;

};