#include "Player.h"
#include "raylib.h"
#include <vector>
#include "Bullet.h"
#include "BulletPool.h"
#include "WeaponType.h"
#include <cmath>

Player::Player()
{
	Vector2 startPosition = { 960.0f, 540.0f };
	playerSize = 30.0f;
	playerSpeed = 220.0f;
	color = RED;
	playerPosition = startPosition;
	playerHealth = playerMaxHealth;
	currentWeapon = WeaponType::AR;
	fireTimer = 0.0f;
	ShotgunFirRate = 0.5f;
	ARFireRate = 0.2f;
	fireRate = ARFireRate;
	lastMovementDirection = { 1.0f, 0.0f };
}

void Player::Update(float deltaTime)
{
	PlayerInput(deltaTime);

	mousePosition = GetMousePosition();
	direction = { mousePosition.x - playerPosition.x, mousePosition.y - playerPosition.y };
	float length = sqrtf(direction.x * direction.x + direction.y * direction.y);
	if (length > 0.f)
	{
		direction.x /= length;
		direction.y /= length;
	}

	fireTimer += deltaTime;
	if (fireTimer >= fireRate)
	{
		Shoot();
		fireTimer = 0.0f;
	}
}

void Player::Draw() const
{
	DrawCircle(playerPosition.x, playerPosition.y, playerSize, color);
}

void Player::PlayerInput(float deltaTime)
{
	Vector2 movementInput = { 0.0f, 0.0f };

	if (IsKeyDown(KEY_W))
	{
		playerPosition.y -= playerSpeed * deltaTime;
		movementInput.y -= 1.0f;
	}
	if (IsKeyDown(KEY_S))
	{
		playerPosition.y += playerSpeed * deltaTime;
		movementInput.y += 1.0f;
	}
	if (IsKeyDown(KEY_A))
	{
		playerPosition.x -= playerSpeed * deltaTime;
		movementInput.x -= 1.0f;
	}
	if (IsKeyDown(KEY_D))
	{
		playerPosition.x += playerSpeed * deltaTime;
		movementInput.x += 1.0f;
	}

	float moveLength = sqrtf(movementInput.x * movementInput.x + movementInput.y * movementInput.y);
	if (moveLength > 0.0f)
	{
		lastMovementDirection.x = movementInput.x / moveLength;
		lastMovementDirection.y = movementInput.y / moveLength;
	}

	if (IsKeyPressed(KEY_Q) || IsKeyPressed(KEY_TAB))
	{
		SwitchWeapon();
	}
}

void Player::Reset()
{
	playerPosition = { 960.0f, 540.0f };
	playerHealth = playerMaxHealth;
}

void Player::SwitchWeapon()
{
	if (currentWeapon == WeaponType::AR)
	{
		currentWeapon = WeaponType::SHOTGUN;
		fireRate = ShotgunFirRate;
	}
	else
	{
		currentWeapon = WeaponType::AR;
		fireRate = ARFireRate;
	}

	fireTimer = 0.0f;
}

void Player::Shoot()
{
	if (currentWeapon == WeaponType::AR)
	{
		Vector2 mousePos = GetMousePosition();
		Vector2 shootDirection = { mousePos.x - playerPosition.x, mousePos.y - playerPosition.y };

		float length = sqrtf(shootDirection.x * shootDirection.x + shootDirection.y * shootDirection.y);
		if (length > 0.0f)
		{
			shootDirection.x /= length;
			shootDirection.y /= length;
		}
		else
		{
			shootDirection = { 1.0f, 0.0f };
		}

		BulletPool::GetInstance().Spawn(playerPosition, shootDirection, 500.0f);
	}
	else
	{
		Vector2 shootDirection = lastMovementDirection;

		if (shootDirection.x == 0.0f && shootDirection.y == 0.0f)
		{
			shootDirection = { 1.0f, 0.0f };
		}

		float spreadAngle = 15.0f;
		float spreadRad = spreadAngle * 3.14159f / 180.0f;
		Vector2 perp = { -shootDirection.y, shootDirection.x };

		BulletPool::GetInstance().Spawn(playerPosition, shootDirection, 400.0f);

		Vector2 leftDir = {
			shootDirection.x * cosf(spreadRad) - perp.x * sinf(spreadRad),
			shootDirection.y * cosf(spreadRad) - perp.y * sinf(spreadRad)
		};
		BulletPool::GetInstance().Spawn(playerPosition, leftDir, 400.0f);

		Vector2 rightDir = {
			shootDirection.x * cosf(spreadRad) + perp.x * sinf(spreadRad),
			shootDirection.y * cosf(spreadRad) + perp.y * sinf(spreadRad)
		};
		BulletPool::GetInstance().Spawn(playerPosition, rightDir, 400.0f);
	}
}