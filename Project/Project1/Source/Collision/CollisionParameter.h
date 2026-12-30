#pragma once
#include "DxLib.h"

struct Body
{
	VECTOR pos;
	VECTOR prevPos; //前のフレーム座標
	VECTOR move;
	float width;
	float height;
	bool Ground;
	int moveBlock; //動く床
};
