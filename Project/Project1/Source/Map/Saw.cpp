#include "Saw.h"
#include "../Camera/Camera.h"

#define SAW_NUM (20)

SawData g_SawData[SAW_NUM] = { 0 };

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

}

void CreateSaw(VECTOR pos)
{

}

void UpdateSaw()
{

}

void DrawSaw()
{

}
