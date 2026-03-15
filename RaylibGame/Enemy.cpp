#include "Enemy.h"
#include "GameManager.h"
#include <cmath>

Enemy::Enemy()
	: position({ 0.0f, 0.0f }),
	velocity({ 0.0f, 0.0f }),
	speed(100.0f),
	size(20.0f),
	health(100),
	maxHealth(100),
	damage(10),
	pointValue(10),
	color(RED),
	active(false)
{
}

void Enemy::Activate(Vector2 startPosition)
{
	position = startPosition;
	health = maxHealth;
	active = true;
}

void Enemy::SetStats(float EnemySpeed, float EnemySize, int EnemyHealth, int EnemyDamage, int EnemyPointValue, Color EnemyColor)
{
	speed = EnemySpeed;
	size = EnemySize;
	health = EnemyHealth;
	maxHealth = EnemyHealth;
	damage = EnemyDamage;
	pointValue = EnemyPointValue;
	color = EnemyColor;
}

void Enemy::Update(float deltaTime, Vector2 playerPosition)
{
	if (!active) return;

	Vector2 direction = { playerPosition.x - position.x, playerPosition.y - position.y };

	float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
	if (length > 0)
	{
		direction.x /= length;
		direction.y /= length;
	}

	position.x += direction.x * speed * deltaTime;
	position.y += direction.y * speed * deltaTime;																													
}

void Enemy::Draw() const
{
		if (!active) return;
		DrawCircleV(position, size, color);

		float healthBarWidth = size * 2;
		float healthBarHeight = 5.0f;
		float healthPercentage = (float)health / maxHealth;

		DrawRectangle(position.x - healthBarWidth / 2, position.y - size - 10, healthBarWidth, healthBarHeight, RED);
		DrawRectangle(position.x - healthBarWidth / 2, position.y - size - 10, healthBarWidth * healthPercentage, healthBarHeight, GREEN);
}

void Enemy::TakeDamage(int damageAmount)
{
	health -= damageAmount;
	if (health <= 0)
	{
		health = 0;
		active = false;
		GameManager::Instance().AddScore(pointValue);
	}
}

void Enemy::Deactivate()
{
	active = false;
}