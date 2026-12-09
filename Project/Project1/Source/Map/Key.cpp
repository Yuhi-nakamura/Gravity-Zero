#include "Key.h"

#define KEY_NUM (10)
#define KEY_HEIGHT (50.0f)
#define KEY_WIDTH (50.0f)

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