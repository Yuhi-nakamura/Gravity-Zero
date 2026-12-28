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
void CreateMoveBlock();
void UpdateMoveBlock();
void DrawMoveBlock();