#pragma once

#include "raylib.h"

class Bullet
{

private:

	Vector2 position;
	Vector2 velocity;

	float speed;
	float radius;

	bool active;

public:

	Bullet();

	void Activate(Vector2 startPosition, Vector2 direction, float bulletSpeed);
	void Deactivate();
	bool IsActive() const { return active; }

	void Update(float deltaTime);
	void Draw() const;

	Vector2 GetPosition() const { return position; }
	float GetRadius() const { return radius; }
	bool IsOffScreen() const;

};