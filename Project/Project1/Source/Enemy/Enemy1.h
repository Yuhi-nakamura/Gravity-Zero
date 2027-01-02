#pragma once
#include "EnemyParameter.h"

#define ENEMY_1_NUM (5)

//ŠÖ”
void InitEnemy1();
void LoadEnemy1();
void StartEnemy1();
void StepEnemy1();
void UpdateEnemy1();
void DrawEnemy1();
void FinEnemy1();

//€–S
void EnemyDead(EnemyData* enemy);

//ƒvƒŒƒCƒ„[‚Æ‚ÌÚG
void PlayerHitEnemy(EnemyData* enemy);