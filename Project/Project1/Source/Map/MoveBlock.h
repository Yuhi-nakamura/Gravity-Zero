#pragma once
#include "MapParameter.h"

#define MOVE_BLOCK_NUM (20)

struct MoveBlockData
{
	bool active;
	Body body;
	VECTOR startPos;//ˆÚ“®ŠJn
	VECTOR endPos;//ˆÚ“®I—¹
	float speed;
	bool direction;//•ûŒü
};

extern MoveBlockData g_MoveBlock[MOVE_BLOCK_NUM];

void InitMoveBlock();
void LoadMoveBlock();
void CreateMoveBlock(VECTOR pos);
void UpdateMoveBlock();
void DrawMoveBlock();