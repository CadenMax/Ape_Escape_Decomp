#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short field0;
    short state;
    short index;
    short counter;
    short entry;
    short other;
    short value;
    unsigned char padE[4];
    short field12;
    short field14;
    short field16;
} Task;

extern Game D_800EC410_game;

int Gimmick_CountSlideZInit_80140C00(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->index];
    short x = object->x;
    short y = object->y;
    short z = object->z;
    SpawnEntry *entry;

    object->baseX = x;
    object->baseY = y;
    object->baseZ = z;
    object->flags |= 0x8000;
    task->state = 0;
    task->counter = 0;
    task->field16 = -1;
    if (task->entry >= 0) {
        entry = &D_800EC410_game.gimmickEntries[task->entry];
        entry->unk6 = task->value;
    }
    if (task->other >= 0) {
        entry = &D_800EC410_game.gimmickEntries[task->other];
        entry->unk6 = task->value;
    }
    return 0;
}
