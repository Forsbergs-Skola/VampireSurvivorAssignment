#pragma once

#include "GameState.h"
#include "Player.h"
#include "EnemyPool.h"
#include "BulletPool.h"

class PlayingState : public GameState
{

private: 

	EnemyPool enemyPool;

	float spawnTimer;
	float spawnInterval;
	float gameTimer;

public:

	PlayingState();

	void Enter() override;
	void Exit() override;
	const char* Update(float deltaTime) override;
	void Draw() const override;
	void CollisionCheck();
	const char* GetStateName() const override { return "Playing"; }

};