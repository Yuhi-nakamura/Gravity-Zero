#pragma once
#include "../Collision/CollisionParameter.h"

void InitKey();
void LoadKey();
void CreateKey(VECTOR pos);
void UpdateKey();
void DrawKey();

struct KeyData
{
	bool active;
	int handle;
	Body body;
};