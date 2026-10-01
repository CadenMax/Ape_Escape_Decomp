#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short field0;
    short state;
    short object;
    unsigned short counter;
    short field8;
    short fieldA;
    short mode;
    short entry1;
    short entry2;
    short field12;
} Task;

extern Game D_800EC410_game;

// Gimmick init paired with Gimmick_CountSinkUpdate_8008F61C (bns 037800/042800/044800): records the base position, sets both linked entries' unk6 to sizeY, state 3 or 0 by mode, clears the sound handle.
int Gimmick_CountSinkInit_8008F548(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->object];
    short x = object->x;
    short y = object->y;
    short z = object->z;
    object->baseX = x;
    object->baseY = y;
    object->baseZ = z;
    if (task->entry1 >= 0) {
        SpawnEntry *entry = &D_800EC410_game.spawnEntries[task->entry1];
        entry->unk6 = object->sizeY;
    }
    if (task->entry2 >= 0) {
        SpawnEntry *entry = &D_800EC410_game.spawnEntries[task->entry2];
        entry->unk6 = object->sizeY;
    }
    if (task->mode == 0) {
        task->state = 3;
        task->counter = 0;
    } else {
        task->state = 0;
        task->counter = object->sizeY;
    }
    task->field12 = -1;
    return 0;
}
