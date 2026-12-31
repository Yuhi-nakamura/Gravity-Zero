#include "MapManager.h"
#include "MapParameter.h"
#include "MapChip.h"
#include "Block.h"
#include "../Collision/Collision.h"
#include "Key.h"
#include "Saw.h"
#include "GravityLine.h"
#include "MoveBlock.h"

void InitMap()
{
	InitSaw();
	InitGravityLine();
	InitMoveBlock();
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
	CreateMoveBlock(VGet(500,300,0));
}

void UpdateMap()
{
	UpdateSaw();
	UpdateGravityLine();
	UpdateMoveBlock();
}

void DrawMap()
{
	DrawBlock();
	DrawKey();
	DrawSaw();
	DrawGravityLine();
	DrawMoveBlock();
}

void FinMap()
{

}

//マップとの当たり判定と移動処理
void MoveWithMapCollisin(Body* body)
{
	//前のフレームの床番号
	int oldmoveblock = body->moveBlock;

	//直前の座標保存
	body->prevPos = body->pos;

	//接地状態をリセット
	body->Ground = false;
	body->moveBlock = -1;

	if (oldmoveblock >= 0 && oldmoveblock < MOVE_BLOCK_NUM)
	{
		body->pos.x += g_MoveBlock[oldmoveblock].body.move.x;
	}

	//X軸の衝突処理
	ResolveMapCollisionX(body, PLAYER_CHECK_NUM);

	//Y軸の衝突処理
	ResolveMapCollisionY(body, PLAYER_CHECK_NUM);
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

			MapChipData mapchipData = GetMapChipData(x, y);

			if (mapchipData.mapChip == BLOCK_TYPE_NONE || mapchipData.mapChip == THORN_BLOCK)continue;

			BlockData* block = mapchipData.data; //マップチップに対応する情報を取得
			if (block == nullptr)continue; //存在しなければスキップ

			if (CheckSquareSquarebody(self, &block->body))
			{
				//衝突した時の位置補正
				if (self->move.x > 0.0f && self->prevPos.x + self->width <= block->body.pos.x)
				{
					self->pos.x = block->body.pos.x - self->width;
					self->move.x = 0.0f;
				}
				else if (self->move.x < 0.0f && self->prevPos.x >= block->body.pos.x + block->body.width)
				{
					self->pos.x = block->body.pos.x + block->body.width;
					self->move.x = 0.0f;
				}
			}
		}
	}
}

//負荷軽減Y軸衝突
void ResolveMapCollisionY(Body* self, int range)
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

	//Y軸だけ移動
	self->pos.y += self->move.y;

	//左上からチェック
	for (int y = top; y <= bottom; y++)
	{
		//マップチップからはみ出したら処理しない
		if (y < 0 || y >= MAP_CHIP_Y_NUM)continue;

		for (int x = left; x <= right; x++)
		{
			//マップチップからはみ出したら処理しない
			if (x < 0 || x >= MAP_CHIP_X_NUM)continue;

			MapChipData mapchipData = GetMapChipData(x, y);

			if (mapchipData.mapChip == BLOCK_TYPE_NONE || mapchipData.mapChip == THORN_BLOCK)continue;

			BlockData* block = mapchipData.data; //マップチップに対応する情報を取得
			if (block == nullptr)continue; //存在しなければスキップ

			if (CheckSquareSquarebody(self, &block->body))
			{
				//上下の衝突位置補正
				if (self->move.y > 0.0f && self->prevPos.y + self->height <= block->body.pos.y)
				{
					self->pos.y = block->body.pos.y - self->height;
					self->Ground = true;
					self->move.y = 0.0f;
				}
				else if (self->move.y < 0.0f && self->prevPos.y >= block->body.pos.y + block->body.height)
				{
					self->pos.y = block->body.pos.y + block->body.height;
					self->Ground = true;
					self->move.y = 0.0f;
				}
			}
		}
		
	}

	MoveBlockData* moveblock = g_MoveBlock;
	for (int i = 0; i < MOVE_BLOCK_NUM; i++, moveblock++)
	{
		if (moveblock->active)
		{
			if (CheckSquareSquarebody(self, &moveblock->body))
			{
				if (self->move.y > 0.0f && self->prevPos.y + self->height <= moveblock->body.prevPos.y)
				{
					self->pos.y = moveblock->body.pos.y - self->height;
					self->Ground = true;
					self->move.y = 0.0f;
					self->moveBlock = i;
				}
				else if (self->move.y < 0.0f && self->prevPos.y + self->height >= moveblock->body.prevPos.y + moveblock->body.height)
				{
					self->pos.y = moveblock->body.pos.y + moveblock->body.height;
					self->Ground = true;
					self->move.y = 0.0f;
					self->moveBlock = i;
				}
			}
		}
	}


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