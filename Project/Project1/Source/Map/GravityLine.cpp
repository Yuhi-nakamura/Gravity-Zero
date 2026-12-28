#include "GravityLine.h"
#include "../Player/Player.h"
#include "../Camera/Camera.h"
#include "../Collision/Collision.h"
#include "../Gravity/Gravity.h"

#define GRAVITYLINE_NUM (20)

GravityLineData g_GravityLine[GRAVITYLINE_NUM] = { 0 };
//int g_GravityLinehandle = { 0 };

void InitGravityLine()
{
	GravityLineData* GravityLine = g_GravityLine;
	for (int i = 0; i < GRAVITYLINE_NUM; i++, GravityLine++)
	{
		GravityLine->active = false;
		GravityLine->playerHit = false;
		//GravityLine->handle = -1;
		GravityLine->body.pos = VGet(0, 0, 0);
		GravityLine->body.width = 0.0f;
		GravityLine->body.height = 0.0f;
	}
}

void CreateGravityLine(VECTOR pos)
{
	GravityLineData* GravityLine = g_GravityLine;
	for (int i = 0; i < GRAVITYLINE_NUM; i++, GravityLine++)
	{
		if (!GravityLine->active)
		{
			GravityLine->active = true;
			GravityLine->playerHit = false;
			GravityLine->body.pos = pos;
			GravityLine->body.width = 200.0f;
			GravityLine->body.height = 10.0f;
			return;
		}
	}
}

void DrawGravityLine()
{
	CameraData camera = GetCamera();
	GravityLineData* GravityLine = g_GravityLine;
	for (int i = 0; i < GRAVITYLINE_NUM; i++, GravityLine++)
	{
		if (GravityLine->active)
		{
			DrawLine((GravityLine->body.pos.x - 1) - camera.posX, (GravityLine->body.pos.y - 1) - camera.posY,
				(GravityLine->body.pos.x + GravityLine->body.width - 1 )- camera.posX, (GravityLine->body.pos.y - 1) - camera.posY,
				GetColor(0, 180, 220));
			DrawLine(GravityLine->body.pos.x - camera.posX, GravityLine->body.pos.y - camera.posY,
				GravityLine->body.pos.x + GravityLine->body.width - camera.posX,GravityLine->body.pos.y - camera.posY,
				GetColor(100, 200, 255));
			DrawLine((GravityLine->body.pos.x + 1) - camera.posX, (GravityLine->body.pos.y + 1) - camera.posY,
				GravityLine->body.pos.x + GravityLine->body.width - camera.posX, (GravityLine->body.pos.y + 1) - camera.posY,
				GetColor(200, 255, 255));
		}
	}
}

void UpdateGravityLine()
{
	PlayerData* player = GetPlayer();
	GravityLineData* GravityLine = g_GravityLine;
	for (int i = 0; i < GRAVITYLINE_NUM; i++, GravityLine++)
	{
		if (GravityLine->active)
		{
			if (CheckSquareSquarebody(&player->body, &GravityLine->body))
			{
				if (!GravityLine->playerHit)
				{
					ReverseGravity();
					GravityLine->playerHit = true;
				}
			}
			else
			{
				GravityLine->playerHit = false;
			}
		}
	}
}