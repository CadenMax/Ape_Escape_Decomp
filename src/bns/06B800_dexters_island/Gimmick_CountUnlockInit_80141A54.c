#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short type;                         // 0x00 SpawnEntry.type
    short state;
    short roomObj;                      // 0x04 SpawnEntry.roomObj
    short counter;
    short watchEntry;                   // spawn entry whose count is compared with threshold
    short threshold;                    // count at which it fires
    short eventCam;                     // event camera number + 1
    short target;                       // spawn entry set to state 5 when it fires
} Task;

extern Game D_800EC410_game;

int Gimmick_CountUnlockInit_80141A54(Task *task)
{
    SpawnEntry *entry;

    task->counter = 0;
    entry = &D_800EC410_game.gimmickEntries[task->watchEntry];
    if (entry->count >= task->threshold) {
        task->state = 2;
        entry = &D_800EC410_game.gimmickEntries[task->target];
        entry->state = 5;
    } else {
        task->state = 0;
    }
    return 0;
}
