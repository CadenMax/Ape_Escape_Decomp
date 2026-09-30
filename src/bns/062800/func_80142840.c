#include "ctx.h"
#include "roommodel.h"
#include "game.h"

typedef struct RoomObj {
    short x, y, z;
    unsigned char pad6[8];
    short link;
    unsigned char pad10[0x18];
    short savedZ;
    unsigned char pad2A[4];
    short field2E;
    unsigned char pad30[8];
} Object;

typedef struct SpawnEntry {
    short field0, state;
    unsigned char pad4[0x14];
} Entry;

typedef struct {
    short field0, state, object, counter, entry, fieldA, offsetZ, value;
} Task;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

int func_80142840(Task *task)
{
    Object *object = &D_800EC410.roomObjs[task->object];
    Entry *entry = &D_800EC410.spawnEntries[task->entry];
    if (entry->state == 1) {
        task->state = 3;
        object->z += task->offsetZ;
        object->field2E = task->value;
        object->savedZ = object->z;
        object = &D_800EC410.roomObjs[task->object + 1];
        object->z += task->offsetZ;
        object->field2E = task->value;
        object->savedZ = object->z;
        if (object->link >= 0) {
            D_800B4E24[object->link].posZ = object->z;
        }
    } else {
        task->state = 0;
        task->counter = 0;
        object->savedZ = object->z;
        object = &D_800EC410.roomObjs[task->object + 1];
        object->savedZ = object->z;
    }
    return 0;
}
