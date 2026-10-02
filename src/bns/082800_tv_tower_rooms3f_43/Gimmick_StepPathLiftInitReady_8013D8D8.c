#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 targetEntry;                    // spawn entry whose state this sets: 5 here (armed); the Update sets 2 when a run starts (showing its room object's model) and 5 when it ends
} Arg;

extern Game D_800EC410_game;

s32 Gimmick_StepPathLiftInitReady_8013D8D8(Arg *g) {
    RoomObj *obj;
    SpawnEntry *e;

    obj = &D_800EC410_game.roomObjs[g->roomObj];
    obj->flags = (obj->flags & 0xFFF0) | 1;
    e = &D_800EC410_game.gimmickEntries[g->targetEntry];
    e->state = 5;
    g->state = 1;
    g->unk6 = 0;
    return 0;
}
