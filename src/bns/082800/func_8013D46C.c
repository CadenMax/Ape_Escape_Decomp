#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short field0, state, object, counter;
    short entries[4];
} Task;

extern Game D_800EC410;

int func_8013D46C(Task *task)
{
    RoomObj *object = D_800EC410.roomObjs;
    SpawnEntry *entry;
    int i;
    task->counter = 0;
    entry = &D_800EC410.spawnEntries[task->entries[0]];
    object += task->object;
    if (entry->state == 0) {
        task->state = 0;
    } else {
        task->state = 1;
        object->kind &= 0xFF;
        for (i = 0; i < 2; i++) {
            if (task->entries[i + 2] >= 0) {
                SpawnEntry *linked = &D_800EC410.spawnEntries[task->entries[i + 2]];
                object = &D_800EC410.roomObjs[linked->roomObj];
                object->flags |= 0x8000;
            }
        }
    }
    return 0;
}
