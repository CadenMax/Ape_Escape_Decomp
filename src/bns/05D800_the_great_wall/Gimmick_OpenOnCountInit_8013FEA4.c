#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short type;                         // 0x00 SpawnEntry.type
    short state;
    short roomObj;                      // 0x04 SpawnEntry.roomObj
    short counter;
    short steps;                        // the run ends when the box's unk32 step counter reaches steps * 2 + 1
    short watchEntry;                   // spawn entry whose count is compared with threshold
    short threshold;                    // count that opens it
    unsigned char padE[4];
    short field12;
    short field14;                      // probably the saved state (non-zero = already open, state 2); include/roomobj.h:101 says Gimmick_SaveState keeps saved states in unk14 for some types
    short field16;
} Task;

extern Game D_800EC410_game;

int Gimmick_OpenOnCountInit_8013FEA4(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->roomObj];
    SpawnEntry *entry;

    if (task->field14 == 0) {
        entry = &D_800EC410_game.gimmickEntries[task->watchEntry];
        if (entry->count < task->threshold) {
            object->flags = (object->flags & 0xFFF0) | 1;
            task->state = 0;
            task->counter = 0;
        } else {
            task->state = 2;
        }
    } else {
        task->state = 2;
    }
    return 0;
}
