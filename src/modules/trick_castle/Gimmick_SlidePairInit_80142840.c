#include "ctx.h"
#include "roommodel.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short field0, state, object, counter, entry, fieldA, offsetZ, value;
} Task;

extern Game D_800EC410_game;
extern RoomModel *D_800B4E24_roomModels;

int Gimmick_SlidePairInit_80142840(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->object];
    SpawnEntry *entry = &D_800EC410_game.gimmickEntries[task->entry];
    if (entry->state == 1) {
        task->state = 3;
        object->z += task->offsetZ;
        object->unk2E = task->value;
        object->baseZ = object->z;
        object = &D_800EC410_game.roomObjs[task->object + 1];
        object->z += task->offsetZ;
        object->unk2E = task->value;
        object->baseZ = object->z;
        if (object->model >= 0) {
            D_800B4E24_roomModels[object->model].posZ = object->z;
        }
    } else {
        task->state = 0;
        task->counter = 0;
        object->baseZ = object->z;
        object = &D_800EC410_game.roomObjs[task->object + 1];
        object->baseZ = object->z;
    }
    return 0;
}
