#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short type, state, object, counter; // 0x00 SpawnEntry.type
    short entries[4];
} Task;

extern Game D_800EC410_game;

// Room 0x41 gimmick update: when entry unk8's state becomes 1, clears this gimmick's own room object's motion bits (kind &= 0xFF) and sets flag 0x8000 on the room objects of entries unkC / unkE.
int Gimmick_StopOnTriggerUpdate_8013D548(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->object];
    SpawnEntry *entry = &D_800EC410_game.gimmickEntries[task->entries[0]];
    int i;
    if (task->state == 0 && entry->state == 1) {
        task->state = 1;
        object->kind &= 0xFF;
        for (i = 0; i < 2; i++) {
            if (task->entries[i + 2] >= 0) {
                SpawnEntry *linked = &D_800EC410_game.gimmickEntries[task->entries[i + 2]];
                object = &D_800EC410_game.roomObjs[linked->roomObj];
                object->flags |= 0x8000;
            }
        }
    }
    return 0;
}
