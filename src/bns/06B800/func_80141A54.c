#include "ctx.h"
#include "game.h"

typedef struct SpawnEntry {
    short field0;
    short state;
    unsigned char pad4[0x12];
    short frame;
} Entry;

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

extern Game D_800EC410;

int func_80141A54(Task *task)
{
    Entry *entry;

    task->counter = 0;
    entry = &D_800EC410.spawnEntries[task->index];
    if (entry->frame >= task->limit) {
        task->state = 2;
        entry = &D_800EC410.spawnEntries[task->other];
        entry->state = 5;
    } else {
        task->state = 0;
    }
    return 0;
}
