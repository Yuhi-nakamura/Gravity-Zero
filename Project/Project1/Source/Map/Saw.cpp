#include "Saw.h"
#include "../Camera/Camera.h"
#include "../Player/Player.h"
#include "../Collision/Collision.h"

#define SAW_NUM (20)
#define SAW_WIDTH (100)
#define SAW_HEIGHT (100)

SawData g_SawData[SAW_NUM] = { 0 };
int g_Sawhandle = { 0 };

void InitSaw()
{
	SawData* saw = g_SawData;
	for (int i = 0; i < SAW_NUM; i++,saw++)
	{
		saw->active = false;
		saw->body.pos = VGet(0, 0, 0);
		saw->body.width = 0.0f;
		saw->body.height = 0.0f;
		saw->angle = 0.0f;
		saw->handle = -1;
	}
}

void LoadSaw()
{
	g_Sawhandle = LoadGraph("Data/Map/marunoko.png");

	if (g_Sawhandle == -1)
	{
		MessageBox(NULL, "marunoko.pngを読み込めません",
			"エラー", MB_OK);
	}
}

void CreateSaw(VECTOR pos)
{
	//未使用を探す
	SawData* Saw = g_SawData;
	for (int i = 0; i < SAW_NUM; i++, Saw++)
	{
		if (!Saw->active)
		{
			Saw->active = true;
			Saw->body.width = SAW_WIDTH;
			Saw->body.height = SAW_HEIGHT;
			Saw->angle = 0.0f;
			Saw->handle = g_Sawhandle;
			Saw->body.pos = pos;
			return;
		}
	}
}

void UpdateSaw()
{
	PlayerData* player = GetPlayer();
	SawData* Saw = g_SawData;
	for (int i = 0; i < SAW_NUM; i++, Saw++)
	{
		if (Saw->active)
		{
			Saw->angle += 0.1f;

			if (CheckSquareSquarebody(&player->body, &Saw->body) && player->active)
			{
				PlayerDead();
			}
		}
	}
	return;
}

void DrawSaw()
{
	CameraData camera = GetCamera();
	SawData* Saw = g_SawData;
	for (int i = 0; i < SAW_NUM; i++, Saw++)
	{
		if (Saw->active)
		{
			DrawRotaGraph(Saw->body.pos.x + Saw->body.width / 2- camera.posX, Saw->body.pos.y + Saw->body.height / 2 - camera.posY, 1.0, Saw->angle, Saw->handle, TRUE);
		}
	}
}
