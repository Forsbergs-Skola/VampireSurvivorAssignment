#pragma once

#include "raylib.h"
#include "WeaponType.h"

class Player
{

protected:

	

private:

	Player();
	Player(const Player&) = delete;
	Player& operator=(const Player&) = delete;

	Vector2 playerPosition;
	Vector2 direction;
	Vector2 mousePosition;
	Vector2 lastMovementDirection;
	Color color;
	float playerSize = 40.0f;
	float playerSpeed = 200.0f;
	float playerHealth;
	float playerMaxHealth = 1000.0f;
	float length;

	WeaponType currentWeapon;
	float fireTimer;           
	float fireRate;             
	float ARFireRate;   
	float ShotgunFirRate;


public:

	static Player& Instance()
	{
		static Player instance;
		return instance;
	}

	void Update(float deltaTime);
	void Draw() const;
	void PlayerInput(float deltaTime);
	void Reset();
	Vector2 GetPosition() const { return playerPosition; }

	void SwitchWeapon();
	WeaponType GetCurrentWeapon() const { return currentWeapon; }
	void Shoot();
};