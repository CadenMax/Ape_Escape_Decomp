#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short type, state, object, counter; // 0x00 Mechanism.type
    short entries[4];
} Task;

extern Game D_800EC410_game;

// Room 0x41 mechanism init: if entry unk8's state is already nonzero, clears this mechanism's own room object's motion bits (kind &= 0xFF) and sets flag 0x8000 on the room objects of entries unkC / unkE.
int Mechanism_StopOnTriggerInit_8013D46C(Task *task)
{
    RoomObj *object = D_800EC410_game.roomObjs;
    Mechanism *entry;
    int i;
    task->counter = 0;
    entry = &D_800EC410_game.mechanisms[task->entries[0]];
    object += task->object;

    if (entry->state == 0) {
        task->state = 0;
    } else {
        task->state = 1;
        object->kind &= 0xFF;

        for (i = 0; i < 2; i++) {
            if (task->entries[i + 2] >= 0) {
                Mechanism *linked = &D_800EC410_game.mechanisms[task->entries[i + 2]];
                object = &D_800EC410_game.roomObjs[linked->roomObj];
                object->flags |= 0x8000;
            }
        }
    }

    return 0;
}
