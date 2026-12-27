#include "MapManager.h"
#include "MapParameter.h"
#include "MapChip.h"
#include "Block.h"
#include "../Collision/Collision.h"
#include "Key.h"
#include "Saw.h"
#include "GravityLine.h"

void InitMap()
{
	InitSaw();
	InitGravityLine();
}

void LoadMap()
{
	LoadMapChipData();
	LoadBlock();
	LoadSaw();
}

void StartMap()
{
	CreateMap();
}

void UpdateMap()
{
	UpdateSaw();
	UpdateGravityLine();
}

void DrawMap()
{
	DrawBlock();
	DrawKey();
	DrawSaw();
	DrawGravityLine();
}

void FinMap()
{

}

//マップとの当たり判定と移動処理
void MoveWithMapCollisin(Body* body)
{
	//X軸
	body->pos.x += body->move.x;

	for (int y = 0; y < MAP_CHIP_Y_NUM; y++)
	{
		for (int x = 0; x < MAP_CHIP_X_NUM; x++)
		{
			//マップチップ取得
			MapChipData mapChipData = GetMapChipData(x, y);

			//マップチップが0のときは何もない
			if (mapChipData.mapChip == BLOCK_TYPE_NONE || mapChipData.mapChip == THORN_BLOCK)continue;

			//ブロック取得、当たり判定
			BlockData* block = mapChipData.data;
			if (block == nullptr)continue;

			//当たり判定
			if (CheckSquareSquare(body->pos.x, body->pos.y, body->width, body->height, block->pos.x, block->pos.y, block->width, block->height))
			{
				//左
				if (body->move.x > 0.0f)
				{
					//押し出し
					body->pos.x -= (body->pos.x + body->width) - block->pos.x;
				}
				//右
				else if (body->move.x < 0.0f)
				{
					//押し出し
					body->pos.x += (block->pos.x + block->width) - body->pos.x;
				}

				//移動量を0にする
				body->move.x = 0.0f;
			}
		}
	}

	//Y軸
	body->pos.y += body->move.y;

	body->Ground = false;

	// マップチップと当たり判定、押し出し
	for (int y = 0; y < MAP_CHIP_Y_NUM; y++)
	{
		for (int x = 0; x < MAP_CHIP_X_NUM; x++)
		{
			// マップチップ取得
			MapChipData mapChipData = GetMapChipData(x, y);
			// マップチップが0のときはなにもない
			if (mapChipData.mapChip == BLOCK_TYPE_NONE || mapChipData.mapChip == THORN_BLOCK)continue;

			// ブロック取得、当たり判定
			BlockData* block = mapChipData.data;
			if (block == nullptr)continue;
			// 当たり判定
			if (CheckSquareSquare(body->pos.x, body->pos.y, body->width, body->height,
				block->pos.x, block->pos.y, block->width, block->height))
			{
				// 上
				if (body->move.y > 0.0f)
				{
					//押し出す
					body->pos.y -= (body->pos.y + body->height) - block->pos.y;

					// 空中フラグを折る
					body->Ground = true;
				}
				// 下
				else if (body->move.y < 0.0f)
				{
					//押し出す
					body->pos.y += (block->pos.y + block->height) - body->pos.y;

					body->Ground = true;
				}

				// 移動量を0にする
				body->move.y = 0.0f;
			}

		}
	}
}

//負荷軽減X軸衝突
void ResolveMapCollisionX(Body* self, int range)
{
	//座標を添え字に変換
	int x = (int)((self->pos.x + self->width / 2) / MAP_CHIP_WIDTH);
	int y = (int)((self->pos.y + self->height / 2) / MAP_CHIP_HEIGHT);

	//Playerの左上にあるマップチップインデックス
	int left = x - range;
	int top = y - range;

	//Player右下マップチップインデックス
	int right = x + range;
	int bottom = y + range;

	//X軸だけ移動
	self->pos.x += self->move.x;

	//左上からチェック
	for (int y = top; y <= bottom; y++)
	{
		//マップチップからはみ出したら処理しない
		if (y < 0 || y >= MAP_CHIP_Y_NUM)continue;

		for (int x = left; x <= right; x++)
		{
			//マップチップからはみ出したら処理しない
			if (x < 0 || x >= MAP_CHIP_X_NUM)continue;
		}
	}
	//ここからまだ

}

bool ThornHit(Body* body)
{
	//とげ当たり判定

	for (int y = 0; y < MAP_CHIP_Y_NUM; y++)
	{
		for (int x = 0; x < MAP_CHIP_X_NUM; x++)
		{
			//マップチップ取得
			MapChipData mapChipData = GetMapChipData(x, y);

			//マップチップが棘以外無視
			if (mapChipData.mapChip != THORN_BLOCK)continue;

			//ブロック取得、当たり判定
			BlockData* block = mapChipData.data;
			if (block == nullptr)continue;

			if (CheckSquareSquare(body->pos.x, body->pos.y, body->width, body->height,
				block->pos.x, block->pos.y, block->width, block->height))
			{
				return true;
			}
		}
	}
	return false;
}