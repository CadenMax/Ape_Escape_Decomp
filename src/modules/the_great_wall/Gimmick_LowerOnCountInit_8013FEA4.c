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
    short threshold;                    // count that starts the lowering
    unsigned char padE[4];
    short field12;
    short field14;                      // non-zero starts it in state 2 (already lowered); room 0x2C's entry 3 is type 10, so Gimmick_SaveState_8005B150 saves it on exit and Gimmicks_RestoreStates_8005AF6C writes 1 here on re-entry before this init (seen in PCSX-Redux, in-game tests round 14)
    short field16;
} Task;

extern Game D_800EC410_game;

int Gimmick_LowerOnCountInit_8013FEA4(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->roomObj];
    SpawnEntry *entry;

    if (task->field14 == 0) {
        entry = &D_800EC410_game.gimmickEntries[task->watchEntry];
        if (entry->unk16 < task->threshold) {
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
