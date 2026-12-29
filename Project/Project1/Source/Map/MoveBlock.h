#pragma once
#include "MapParameter.h"

struct MoveBlockData
{
	bool active;
	Body body;
	VECTOR startPos;//ˆÚ“®ŠJn
	VECTOR endPos;//ˆÚ“®I—¹
	float speed;
	bool direction;//•ûŒü
};

void InitMoveBlock();
void LoadMoveBlock();
void CreateMoveBlock(VECTOR pos);
void UpdateMoveBlock();
void DrawMoveBlock();