#include "MoveBlock.h"
#include "../Camera/Camera.h"

#define MOVE_BLOCK_HEIGHT (30)
#define MOVE_BLOCK_WIDTH (100)
#define MOVE_BLOCK_SPEED (5)

MoveBlockData g_MoveBlock[MOVE_BLOCK_NUM] = { 0 };
int g_MoveBlockhandle = { 0 };

void InitMoveBlock()
{
	MoveBlockData* moveblock = g_MoveBlock;
	for (int i = 0; i < MOVE_BLOCK_NUM; i++, moveblock++)
	{
		moveblock->active = false;
		moveblock->body.pos = VGet(0, 0, 0);
		moveblock->body.prevPos = VGet(0, 0, 0);
		moveblock->body.move = VGet(0, 0, 0);
		moveblock->body.Ground = false;
		moveblock->body.moveBlock = -1;
		moveblock->body.width = 0.0f;
		moveblock->body.height = 0.0f;
		moveblock->startPos = VGet(0, 0, 0);
		moveblock->endPos = VGet(0, 0, 0);
		moveblock->speed = 0.0f;
		moveblock->direction = false;
	}
}

void LoadMoveBlock()
{

}

void CreateMoveBlock(VECTOR pos)
{
	MoveBlockData* moveblock = g_MoveBlock;
	for (int i = 0; i < MOVE_BLOCK_NUM; i++, moveblock++)
	{
		if (!moveblock->active)
		{
			moveblock->active = true;
			moveblock->startPos = pos;
			moveblock->body.pos = pos;
			moveblock->body.prevPos = pos;
			moveblock->body.move = VGet(0, 0, 0);
			moveblock->body.Ground = false;
			moveblock->body.moveBlock = -1;
			moveblock->endPos = VGet(moveblock->body.pos.x + 300, moveblock->body.pos.y, moveblock->body.pos.z);
			moveblock->body.height = MOVE_BLOCK_HEIGHT;
			moveblock->body.width = MOVE_BLOCK_WIDTH;
			moveblock->speed = MOVE_BLOCK_SPEED;
			moveblock->direction = false;
			return;

		}
	}
}

void UpdateMoveBlock()
{
	MoveBlockData* moveblock = g_MoveBlock;
	for (int i = 0; i < MOVE_BLOCK_NUM; i++, moveblock++)
	{
		if (moveblock->active)
		{
			moveblock->body.prevPos = moveblock->body.pos;

			if (moveblock->direction == false)
			{
				moveblock->body.pos.x += moveblock->speed;
				if (moveblock->body.pos.x >= moveblock->endPos.x)
				{
					moveblock->direction = true;
				}
			}
			else
			{
				moveblock->body.pos.x -= moveblock->speed;
				if (moveblock->body.pos.x <= moveblock->startPos.x)
				{
					moveblock->direction = false;
				}
			}
			moveblock->body.move.x = moveblock->body.pos.x - moveblock->body.prevPos.x;
		}
	}
}

void DrawMoveBlock()
{
	MoveBlockData* moveblock = g_MoveBlock;
	CameraData camera = GetCamera();
	for (int i = 0; i < MOVE_BLOCK_NUM; i++, moveblock++)
	{
		if (moveblock->active)
		{
			DrawBox(moveblock->body.pos.x - camera.posX, moveblock->body.pos.y - camera.posY,
				moveblock->body.pos.x + moveblock->body.width - camera.posX, moveblock->body.pos.y + moveblock->body.height - camera.posY,
			    GetColor(255,255,255),TRUE);
		}
	}
}