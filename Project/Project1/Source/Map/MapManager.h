#pragma once
#include "MapParameter.h"
#include "../Collision/CollisionParameter.h"

void InitMap();
void LoadMap();
void StartMap();
void UpdateMap();
void DrawMap();
void FinMap();

void MoveWithMapCollisin(Body* body);

//棘用
bool ThornHit(Body* body);