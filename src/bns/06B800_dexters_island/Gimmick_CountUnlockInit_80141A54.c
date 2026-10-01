#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short field0;
    short state;
    short field4;
    short counter;
    short index;
    short limit;
    short fieldC;
    short other;
} Task;

extern Game D_800EC410_game;

int Gimmick_CountUnlockInit_80141A54(Task *task)
{
    SpawnEntry *entry;

    task->counter = 0;
    entry = &D_800EC410_game.spawnEntries[task->index];
    if (entry->count >= task->limit) {
        task->state = 2;
        entry = &D_800EC410_game.spawnEntries[task->other];
        entry->state = 5;
    } else {
        task->state = 0;
    }
    return 0;
}
