#include "MapChip.h"
#include "DxLib.h"
#include "../GameSetting/GameSetting.h"
#include "MapParameter.h"
#include "Block.h"
#include "Saw.h"
#include "GravityLine.h"

MapChipData g_MapChip[MAP_CHIP_Y_NUM][MAP_CHIP_X_NUM] = { 0 };

void LoadMapChipData()
{
	FILE* fp;
	if (fopen_s(&fp, "Data/Map/Map.bin", "rb") != 0)//return;
	{
		MessageBox(NULL, "Map.binを開けません", "エラー", MB_OK);
		return;
	}

	for (int i = 0; i < MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < MAP_CHIP_X_NUM; j++)
		{
			int map = fgetc(fp);
			g_MapChip[i][j].mapChip = map;

			if (map == EOF)
			{
				MessageBox(NULL, "Map.binのデータが途中で終わっています",
					"エラー", MB_OK);
				fclose(fp);
				return;
			}
		}
	}
}

void CreateMap()
{
	for (int i = 0; i < MAP_CHIP_Y_NUM; i++)
	{
		for (int j = 0; j < MAP_CHIP_X_NUM; j++)
		{
			MapChipType type = (MapChipType)g_MapChip[i][j].mapChip;
			if (type == BLOCK_TYPE_NONE)
			{
				g_MapChip[i][j].data = nullptr;
				continue;
			}

			VECTOR pos = VGet(j * MAP_CHIP_WIDTH, i * MAP_CHIP_HEIGHT, 0.0f);
			if (type == SAW_BLOCK)
			{
				CreateSaw(pos);
				g_MapChip[i][j].data = nullptr;
			}
			else if (type == GRAVITYLINE_BLOCK)
			{
				CreateGravityLine(pos);
				g_MapChip[i][j].data = nullptr;
			}
			else
			{
				g_MapChip[i][j].data = CreateBlock(type, pos);
			}
		}
	}
}

MapChipData GetMapChipData(int x, int y)
{
	return g_MapChip[y][x];
}