#include "EnemyManager.h"
#include "Enemy1.h"
#include "Enemy2.h"
#include "../Map/MapChip.h"
#include "../Map/MapParameter.h"

int g_EnemyTimer = 0;

void InitEnemy()
{
	g_EnemyTimer = 0;
	
	//各エネミー初期化
	InitEnemy1();
	InitEnemy2();
}

void LoadEnemy()
{
	//各エネミーロード
	LoadEnemy1();
	LoadEnemy2();
}

void StartEnemy()
{
	//各エネミースタート
	StartEnemy1();
	StartEnemy2();
}

void StepEnemy()
{
	//各エネミーステップ
	StepEnemy1();
	StepEnemy2();
}

void UpdateEnemy()
{
	//各エネミー更新
	UpdateEnemy1();
	UpdateEnemy2();
}

void DrawEnemy() 
{
	//各エネミー描画
	DrawEnemy1();
	DrawEnemy2();
}

void FinEnemy()
{
	//各エネミー終了
	FinEnemy1();
	FinEnemy2();
}

void EnemySpawn(EnemyData* enemy)
{
	for (int i = 0; i < MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < MAP_CHIP_X_NUM; j++)
		{
			MapChipData mapchip = GetMapChipData(j, i);

			if (mapchip.mapChip == NORMAL_BLOCK)
			{

			}
		}
	}
}