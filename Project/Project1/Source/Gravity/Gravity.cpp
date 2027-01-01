#include "DxLib.h"
#include "../Player/Player.h"
#include "../Enemy/EnemyParameter.h"
#include "../Enemy/Enemy1.h"
#include <math.h>
#include "Gravity.h"

#define GRAVITY_POWER (0.4f) //1フレームごとに加算する重力加速度
#define FALL_SPEED (10.0f) //落下速度上限

extern EnemyData g_EnemyData;

void InitGravity()
{
	PlayerData* player = GetPlayer();
	player->Inversion = false;
	player->body.move.y = 0.0f;
}

void StepGravity()
{
	PlayerData* player = GetPlayer();

	if (player->Inversion == false)
	{
		player->body.move.y += GRAVITY_POWER;
		if (player->body.move.y > FALL_SPEED)
		{
			player->body.move.y = FALL_SPEED;
		}

	}
	if (player->Inversion == true)
	{
		player->body.move.y -= GRAVITY_POWER;
		if (player->body.move.y < -FALL_SPEED)
		{
			player->body.move.y = -FALL_SPEED;
		}
	}
}

void ReverseGravity()
{

	PlayerData* player = GetPlayer();
	
	if (player == nullptr)return;

	if (player->Inversion == false)
	{
		player->Inversion = true;
		player->body.move.y = 0.0f;
		player->body.Ground = false;
	}
	else if (player->Inversion == true)
	{
		player->Inversion = false;
		player->body.move.y = 0.0f;
		player->body.Ground = false;
	}

	EnemyData* enemy = &g_EnemyData;

	if (RangeGravity(enemy))
	{
		enemy->Inversion = player->Inversion;
	}
}

//Enemy用重力
void StepEnemyGravity(EnemyData* enemy)
{
	/*PlayerData* player = GetPlayer();

	if (player == nullptr)return;*/

	//通常
	if (enemy->Inversion == false)
	{
		enemy->body.move.y += GRAVITY_POWER;

		if (enemy->body.move.y > FALL_SPEED)
		{
			enemy->body.move.y = FALL_SPEED;
		}
	}

	//反転
	else
	{
		enemy->body.move.y -= GRAVITY_POWER;

		if (enemy->body.move.y < -FALL_SPEED)
		{
			enemy->body.move.y = -FALL_SPEED;
		}
	}
}

bool RangeGravity(EnemyData* enemy)
{
	PlayerData* player = GetPlayer();
	if (player == nullptr)
	{
		return false;
	}
	if (enemy == nullptr)
	{
		return false;
	}

	float playercenterX = player->body.pos.x + player->body.width / 2;
	float playercenterY = player->body.pos.y + player->body.height / 2;

	float enemycenterX = enemy->body.pos.x + enemy->body.width / 2;
	float enemycenterY = enemy->body.pos.y + enemy->body.height / 2;

    float distanceX =  fabsf(playercenterX - enemycenterX);

	float distanceY =  fabsf(playercenterY - enemycenterY);

	if (distanceX <= 250 && distanceY <= 250)
	{
		return true;
	}
	else
	{
		return false;
	}
}