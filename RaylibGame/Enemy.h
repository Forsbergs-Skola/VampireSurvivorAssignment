#pragma once

#include "raylib.h"

class Enemy
{
protected:

	Vector2 position;
	Vector2 velocity;

	float speed;
	float size;

	int health;
	int maxHealth;
	int damage;
	int pointValue;

	Color color;

	bool active;

public:

	Enemy();

	virtual ~Enemy() = default;
	virtual void Activate(Vector2 startPosition);
	virtual void Deactivate();
	virtual void Update(float deltaTime, Vector2 playerPosition);
	virtual void Draw() const;
	virtual void TakeDamage(int damageAmount);

	bool IsActive() const { return active; }
	bool IsDead() const { return health <= 0; }

	int GetDamage() const { return damage; }
	int GetPointValue() const { return pointValue; }

	Vector2 GetPosition() const { return position; }

	float GetSize() const { return size; }

	void SetStats(float EnemySpeed, float EnemySize, int EnemyHealth, int EnemyDamage, int EnemyPointValue, Color EnemyColor);

};