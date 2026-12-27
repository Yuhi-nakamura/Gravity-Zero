#pragma once
#include "DxLib.h"
#include "../Collision/CollisionParameter.h"

#define BLOCK_MAX 2048
#define MAP_CHIP_X_NUM (64)
#define MAP_CHIP_Y_NUM (30)
#define MAP_CHIP_WIDTH (50.0f)
#define MAP_CHIP_HEIGHT (50.0f)
#define MAP_CHIP_SAW_WIDTH (100.0f)
#define MAP_CHIP_SAW_HEIGHT (100.0f)

enum MapChipType
{
	BLOCK_TYPE_NONE,
	NORMAL_BLOCK,
	THORN_BLOCK, //ûô
	KEY_BLOCK, //åÆ
	SAW_BLOCK, //ä€ãò
	GRAVITYLINE_BLOCK, //ã≠êßîΩì]
	BLOCK_TYPE_MAX,
};

struct BlockData
{
	bool active;
	int handle;
	MapChipType type;
	VECTOR pos;
	float width;
	float height;
	Body body; //ìñÇΩÇËîªíËÉ{ÉfÉB
};

struct MapChipData
{
	int mapChip;
	BlockData* data;
	//bool isCollision;
};
