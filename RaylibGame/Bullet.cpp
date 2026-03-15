#include "Bullet.h"
#include "GameManager.h"

Bullet::Bullet()
	: position({ 0, 0 })
	, velocity({ 0, 0 })
	, speed(400.0f)
	, radius(5)
	, active(false)
{
}

void Bullet::Activate(Vector2 startPosition, Vector2 direction, float bulletSpeed)
{
	position = startPosition;
	velocity = direction;
	speed = bulletSpeed;
	active = true;
}

void Bullet::Deactivate()
{
	active = false;
}

void Bullet::Update(float deltaTime)
{
	if (!active) return;

	position.x += velocity.x * speed * deltaTime;
	position.y += velocity.y * speed * deltaTime;

	if (IsOffScreen())
	{
		Deactivate();
	}
}

void Bullet::Draw() const
{
	if (!active) return;
	
	DrawCircleV(position, radius, BLUE);
}

bool Bullet::IsOffScreen() const
{
	int screenWidth = GetScreenWidth();  
	int screenHeight = GetScreenHeight(); 

	return position.x < -radius || position.x > screenWidth + radius ||
		position.y < -radius || position.y > screenHeight + radius;
}