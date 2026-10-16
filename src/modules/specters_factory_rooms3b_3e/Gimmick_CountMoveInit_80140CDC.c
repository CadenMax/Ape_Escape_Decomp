#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    short type;                         // 0x00 SpawnEntry.type
    short state;
    short roomObj;                      // 0x04 SpawnEntry.roomObj: :22 roomObjs[it]
    short holdTimer;                    // hold countdown (state 1), zeroed at init (:32)
    short watchEntry;                   // spawn entry whose count the level follows (:35-37)
    short threshold;                    // count at which the level stops and holds; also written into the watched entry's unk6 (:37)
    unsigned char padC[6];
    short level;                        // current level, zeroed at init (:33); Update: y = baseY + levelStepY * level
    short field14;
    short loopSE;                       // Sound_PlayLooped handle for SE 0x7F, -1 = none (:34; Update :83-90)
} Task;

extern Game D_800EC410_game;

int Gimmick_CountMoveInit_80140CDC(Task *task)
{
    RoomObj *object = &D_800EC410_game.roomObjs[task->roomObj];
    short x = object->x;
    short y = object->y;
    short z = object->z;
    SpawnEntry *entry;

    object->baseX = x;
    object->baseY = y;
    object->baseZ = z;
    task->state = 0;
    task->holdTimer = 0;
    task->level = 0;
    task->loopSE = -1;
    if (task->watchEntry >= 0) {
        entry = &D_800EC410_game.gimmickEntries[task->watchEntry];
        entry->unk6 = task->threshold;
    }
    return 0;
}
