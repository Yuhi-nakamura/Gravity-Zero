#pragma once
#include "../Collision/CollisionParameter.h"

void InitSaw();
void LoadSaw();
void CreateSaw(VECTOR pos);
void UpdateSaw();
void DrawSaw();

struct SawData
{
	bool active;
	int handle;
	Body body;
	float angle;
};
