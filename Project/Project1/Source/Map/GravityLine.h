#pragma once
#include "../Collision/CollisionParameter.h"

void InitGravityLine();
//void LoadGravityLine();
void CreateGravityLine(VECTOR pos);
void UpdateGravityLine();
void DrawGravityLine();

struct GravityLineData
{
	bool active;
	bool playerHit;
	//int handle;
	Body body;
};