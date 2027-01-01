#pragma once
#include "../Enemy/EnemyParameter.h"

//ŠÖ”
void InitGravity();
void StepGravity();
void ReverseGravity();//”½“]

//Enemy—p
void StepEnemyGravity(EnemyData*);

//”ÍˆÍ”»’è—p
bool RangeGravity(EnemyData*);