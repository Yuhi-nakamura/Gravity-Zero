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

//マップとの衝突処理
void ResolveMapCollisionX(Body* self, int range);
void ResolveMapCollisionY(Body* self, int range);

//棘用
bool ThornHit(Body* body);