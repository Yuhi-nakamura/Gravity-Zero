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
//キャラの周囲何マス
#define PLAYER_CHECK_NUM (5)

enum MapChipType
{
	BLOCK_TYPE_NONE,
	NORMAL_BLOCK,
	THORN_BLOCK, //棘
	KEY_BLOCK, //鍵
	SAW_BLOCK, //丸鋸
	GRAVITYLINE_BLOCK, //強制反転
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
	Body body; //当たり判定ボディ
};

struct MapChipData
{
	int mapChip;
	BlockData* data;
	//bool isCollision;
};
