#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts event camera 3
} Obj;

extern Game D_800EC410_game;

s32 Gimmick_CamOnTriggerInit_8013EF2C(Obj *g) {
    SpawnEntry *e;
    s32 state;

    e = D_800EC410_game.gimmickEntries + g->watchEntry;
    state = e->state;
    if (state == 1) {
        g->state = state;
    } else {
        g->state = 0;
    }
    return 0;
}
