#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short field0;
    short state;
    short index;
    short counter;
    short entry;
    short value;
    unsigned char padC[6];
    short field12;
    short field14;
    short field16;
} Task;

extern Game D_800EC410_game;

int Gimmick_CountGrowInit_80140224(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->index];
    short x;
    short y;
    short z;
    SpawnEntry *entry;

    object->flags = (object->flags & 0xFFF0) | 1;
    task->state = 0;
    task->counter = 0;
    task->field12 = 0;
    task->field14 = -1;
    x = object->sizeX;
    y = object->sizeY;
    z = object->sizeZ;
    object->unk32 = x;
    object->unk34 = y;
    object->unk36 = z;
    if (task->entry >= 0) {
        entry = &D_800EC410_game.spawnEntries[task->entry];
        entry->unk6 = task->value;
    }
    return 0;
}
