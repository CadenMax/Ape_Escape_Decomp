#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short field0, state, object, counter, entry, fieldA, offsetZ, value;
} Task;

extern Game D_800EC410;
extern RoomModel *D_800B4E24;

int Gimmick_SlidePairInit_80142840(Task *task)
{
    RoomObj *object = &D_800EC410.roomObjs[task->object];
    SpawnEntry *entry = &D_800EC410.spawnEntries[task->entry];
    if (entry->state == 1) {
        task->state = 3;
        object->z += task->offsetZ;
        object->unk2E = task->value;
        object->baseZ = object->z;
        object = &D_800EC410.roomObjs[task->object + 1];
        object->z += task->offsetZ;
        object->unk2E = task->value;
        object->baseZ = object->z;
        if (object->model >= 0) {
            D_800B4E24[object->model].posZ = object->z;
        }
    } else {
        task->state = 0;
        task->counter = 0;
        object->baseZ = object->z;
        object = &D_800EC410.roomObjs[task->object + 1];
        object->baseZ = object->z;
    }
    return 0;
}
