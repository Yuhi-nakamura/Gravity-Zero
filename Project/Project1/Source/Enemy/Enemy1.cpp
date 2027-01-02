#include "DxLib.h"
#include "EnemyParameter.h"
#include "../Collision/Collision.h"
#include "../Map/MapChip.h"
#include "../Map/MapManager.h"
#include "../Sound/Sound.h"
#include "../Gravity/Gravity.h"
#include "../Player/Player.h"
#include "../Animetion/Animetion.h"
#include "Enemy1.h"
#include "../Camera/Camera.h"

//エネミー1関連設定(後で変更)
#define ENEMY_WIDTH (98.0f)
#define ENEMY_HEIGHT (175.0f)
#define ENEMY_RADIUS (20.0f)
#define ENEMY_MOVE_SPEED (3.0f)

//矩形判定のサイズ
#define ENEMY_COLLISION_WIDTH (98)
#define ENEMY_COLLISION_HEIGHT (175)

//デフォルト位置
#define ENEMY_DEFAULT_POS_X (450)
#define ENEMY_DEFAULT_POS_Y (300)


EnemyData g_EnemyData[ENEMY_1_NUM] = {0};

void InitEnemy1()
{
	EnemyData* enemy = g_EnemyData;

	for (int i = 0; i < ENEMY_1_NUM; i++, enemy++)
	{
		enemy->active = false;
		enemy->handle = 0;
		enemy->body.pos = VGet(0.0f, 0.0f, 0.0f);
		enemy->body.move = VGet(0.0f, 0.0f, 0.0f);
		enemy->body.width = 0.0f;
		enemy->body.height = 0.0f;
		enemy->body.Ground = false;
		enemy->Inversion = false;
		enemy->direction = 1;
		enemy->InversionDie = false;
		enemy->stopTimer = 0;
		enemy->movestate = MOVE;
		InitAnimation(&enemy->Enemysutandby);
		InitAnimation(&enemy->Enemymove);
		InitAnimation(&enemy->Enemydie);
		enemy->dieTimer = 0;
	}
}

void LoadEnemy1()
{
	EnemyData* enemy = g_EnemyData;

	int EnemySutandby =  LoadGraph("Data/Enemy/Enemy1.png");
	int EnemyMove  = LoadGraph("Data/Enemy/Enemy1_move.png");
	int EnemyDie  = LoadGraph("Data/Enemy/Enemy1_Die.png");

	for (int i = 0; i < ENEMY_1_NUM; i++, enemy++)
	{
		enemy->Enemysutandby.handle = EnemySutandby;
		enemy->Enemymove.handle = EnemyMove;
		enemy->Enemydie.handle = EnemyDie;
	}
}

void StartEnemy1()
{
	EnemyData* enemy = g_EnemyData;

	for (int i = 0; i < ENEMY_1_NUM; i++, enemy++)
	{

		//生存フラグ
		enemy->active = true;

		//初期位置
		enemy->body.pos.x = ENEMY_DEFAULT_POS_X;
		enemy->body.pos.y = ENEMY_DEFAULT_POS_Y;

		//アニメーション(大きさはあとで変更)
		StartAnimation(&enemy->Enemysutandby, enemy->body.pos.x, enemy->body.pos.y, 1, 1, 468, 408, TRUE, 98, 175);
		StartAnimation(&enemy->Enemymove, enemy->body.pos.x, enemy->body.pos.y, 4, 2, 887, 887, TRUE, 98, 175);
		StartAnimation(&enemy->Enemydie, enemy->body.pos.x, enemy->body.pos.y, 1, 1, 434, 116, TRUE, 98, 175);

		//反転
		enemy->Inversion = false;

		//サイズ
		enemy->body.width = ENEMY_WIDTH;
		enemy->body.height = ENEMY_HEIGHT;

		//接地
		enemy->body.Ground = false;
	}
}

void StepEnemy1()
{
	EnemyData* enemy = g_EnemyData;

	for (int i = 0; i < ENEMY_1_NUM; i++, enemy++)
	{
		if (!enemy->active)continue;

		if (enemy->movestate == MOVE)
		{
			enemy->body.move.x = ENEMY_MOVE_SPEED * enemy->direction;
		}
		else if (enemy->movestate == STOP)
		{
			enemy->body.move.x = 0.0f;
		}
		else if (enemy->movestate == DIE)
		{
			enemy->body.move.x = 0.0f;
		}


		//重力
		StepEnemyGravity(enemy);
	}
}

void UpdateEnemy1()
{
	EnemyData* enemy = g_EnemyData;

	for (int i = 0; i < ENEMY_1_NUM; i++, enemy++)
	{
		//移動前の値を保存
		float BeforeMoving = 0.0f;

		if (!enemy->active)
		{
			enemy->dieTimer++;

			// 約3秒経過したら画像を消す
			if (enemy->dieTimer >= 180)
			{
				enemy->handle = 0;
			}

			continue;
		}

		float BeforeMoveY = enemy->body.move.y;

		BeforeMoving = enemy->body.move.x;

		MoveWithMapCollisin(&enemy->body);

		// 上昇中に天井へぶつかったらしぬ
		if (BeforeMoveY < 0.0f && enemy->body.Ground == true)
		{
			EnemyDead(enemy);
			continue;
		}

		//Enemyの前に障害物があったら引き返す
		if (BeforeMoving != 0.0f && enemy->body.move.x == 0.0f)
		{
			enemy->movestate = STOP;
			enemy->stopTimer = 0;
		}

		if (enemy->movestate == STOP)
		{
			enemy->stopTimer++;

			if (enemy->stopTimer >= 60)
			{
				enemy->direction *= -1;
				enemy->movestate = MOVE;
				enemy->stopTimer = 0;
			}
		}

		if (enemy->body.move.x != 0.0f)
		{
			UpdateAnimation(&enemy->Enemymove);
		}
		if (enemy->body.move.x == 0.0f)
		{
			UpdateAnimation(&enemy->Enemysutandby);
		}


		PlayerData* player = GetPlayer();

		if (player != nullptr)
		{
			//g_EnemyData.Inversion = player->Inversion;

			if (player->active)
			{
				if (CheckSquareSquarebody(&enemy->body, &player->body))
				{
					PlayerHitEnemy(enemy);
				}
			}

			/*if (player->Inversion == true)
			{
				g_EnemyData.Inversion = true;
			}*/
		}


		if (enemy->InversionDie == true)
		{
			UpdateAnimation(&enemy->Enemydie);
		}
	}
}

void DrawEnemy1()
{
	CameraData camera = GetCamera();
	EnemyData* enemy = g_EnemyData;

	for (int i = 0; i < ENEMY_1_NUM; i++, enemy++)
	{
		if (!enemy->active)
		{
			// 3秒経過したら死亡画像を描画しない
			if (enemy->dieTimer < 180)
			{
				DrawAnimation(&enemy->Enemydie,
					enemy->body.pos.x + ENEMY_WIDTH / 2 - camera.posX,
					enemy->body.pos.y + ENEMY_HEIGHT / 2 - camera.posY,
					FALSE, enemy->Inversion);
			}
			continue;
		}

		if (enemy->body.move.x != 0.0f)
		{

			DrawAnimation(&enemy->Enemymove,
				enemy->body.pos.x + ENEMY_WIDTH / 2 - camera.posX, enemy->body.pos.y + ENEMY_HEIGHT / 2 - camera.posY,
				enemy->direction > 0, enemy->Inversion);
		}
		if (enemy->body.move.x == 0.0f)
		{
			DrawAnimation(&enemy->Enemysutandby,
				enemy->body.pos.x + ENEMY_WIDTH / 2 - camera.posX, enemy->body.pos.y + ENEMY_HEIGHT / 2 - camera.posY,
				enemy->direction > 0, enemy->Inversion);
		}
	}
}

void FinEnemy1()
{
	EnemyData* enemy = g_EnemyData;

	DeleteGraph(enemy->Enemysutandby.handle);
	DeleteGraph(enemy->Enemymove.handle);
	DeleteGraph(enemy->Enemydie.handle);
}

void EnemyDead(EnemyData* enemy)
{
	enemy->active = false;
	enemy->dieTimer = 0;
}

void PlayerHitEnemy(EnemyData* enemy)
{
	EnemyDead(enemy);
	//PlaySE();
}
