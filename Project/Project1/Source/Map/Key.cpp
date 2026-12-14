#include "Key.h"
#include "../Camera/Camera.h"
#include "../Player/Player.h"
#include "../Collision/Collision.h"

#define KEY_NUM (10)
#define KEY_HEIGHT (50.0f)
#define KEY_WIDTH (50.0f)

int nowkey; //鍵の現在取得数

KeyData g_KeyData[KEY_NUM] = {0};
int g_Keyhandle = { 0 };

void InitKey()
{
	for (int i = 0; i < KEY_NUM; i++)
	{
		g_KeyData[i].active = false;
		g_KeyData[i].body.height = 0.0f;
		g_KeyData[i].body.width = 0.0f;
		g_KeyData[i].body.Ground = false;
		g_KeyData[i].body.move = VGet(0, 0, 0);
		g_KeyData[i].body.moveBlock = -1;
		g_KeyData[i].body.pos = VGet(0, 0, 0);
		g_KeyData[i].handle = -1;
	}
	nowkey = 0;
}

void LoadKey()
{
	g_Keyhandle = LoadGraph("Data/Map/Key.png");

	if (g_Keyhandle == -1)
	{
		MessageBox(NULL, "Key.pngを読み込めません",
			"エラー", MB_OK);
	}
}

void CreateKey(VECTOR pos)
{
	//未使用のカギを探す
	KeyData* Key = g_KeyData;
	for (int i = 0; i < KEY_NUM; i++, Key++)
	{
		if (!Key->active)
		{
			Key->active = true;
			Key->handle = g_Keyhandle;
			Key->body.pos = pos;
			Key->body.height = KEY_HEIGHT;
			Key->body.width = KEY_WIDTH;

			return;
		}
	}
}

void DrawKey()
{
	CameraData camera = GetCamera();
	KeyData* Key = g_KeyData;

	for (int i = 0; i < KEY_NUM; i++, Key++)
	{
		if (Key->active)
		{
			DrawGraph(Key->body.pos.x - camera.posX, Key->body.pos.y - camera.posY, Key->handle, TRUE);
		}
	}

	DrawFormatString(30, 30, GetColor(255, 255, 255), "KEY : %d / 10", nowkey);
}

void UpdateKey()
{
	KeyData* Key = g_KeyData;
	PlayerData* player = GetPlayer();
	for (int i = 0; i < KEY_NUM; i++, Key++)
	{
		if(Key->active)
		{
			if (CheckSquareSquarebody(&player->body, &Key->body))
			{
				Key->active = false;
				nowkey++;
			}
		}
		
	}
}