#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short field0;
    short state;
    short index;
    short counter;
    short field8;
    short entry;
    short limit;
    unsigned char padE[4];
    short field12;
    short field14;
    short field16;
} Task;

extern Game D_800EC410;

int Gimmick_OpenOnCountInit_8013FEA4(Task *task)
{
    RoomObj *object = &D_800EC410.roomObjs[task->index];
    SpawnEntry *entry;

    if (task->field14 == 0) {
        entry = &D_800EC410.spawnEntries[task->entry];
        if (entry->count < task->limit) {
            object->flags = (object->flags & 0xFFF0) | 1;
            task->state = 0;
            task->counter = 0;
        } else {
            task->state = 2;
        }
    } else {
        task->state = 2;
    }
    return 0;
}
