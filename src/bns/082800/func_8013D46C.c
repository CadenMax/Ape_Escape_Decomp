#include "ctx.h"
#include "game.h"

typedef struct RoomObj {
    unsigned char pad0[0x12];
    unsigned short field12;
    unsigned char pad14[4];
    unsigned short flags;
    unsigned char pad1A[0x1E];
} Object;

typedef struct SpawnEntry {
    short field0, state, object;
    unsigned char pad6[0x12];
} Entry;

typedef struct {
    short field0, state, object, counter;
    short entries[4];
} Task;

extern Game D_800EC410;

int func_8013D46C(Task *task)
{
    Object *object = D_800EC410.roomObjs;
    Entry *entry;
    int i;
    task->counter = 0;
    entry = &D_800EC410.spawnEntries[task->entries[0]];
    object += task->object;
    if (entry->state == 0) {
        task->state = 0;
    } else {
        task->state = 1;
        object->field12 &= 0xFF;
        for (i = 0; i < 2; i++) {
            if (task->entries[i + 2] >= 0) {
                Entry *linked = &D_800EC410.spawnEntries[task->entries[i + 2]];
                object = &D_800EC410.roomObjs[linked->object];
                object->flags |= 0x8000;
            }
        }
    }
    return 0;
}
