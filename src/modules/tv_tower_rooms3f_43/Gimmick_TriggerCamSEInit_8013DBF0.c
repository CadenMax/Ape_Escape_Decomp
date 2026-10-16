#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the camera
    s16 unkA;
    s32 unkC;
    s32 unk10;
    s16 unk14;                          // nonzero starts in state 2 (done); Gimmicks_RestoreStates_8005AF6C writes it from the saved state on room re-entry (the entry's type is 42; 7 was the table index), so a finished camera stays done (seen in PCSX-Redux, in-game tests round 14)
    s16 unk16;
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_TriggerCamSEInit_8013DBF0(Actor *g) {
    SpawnEntry *e;
    s32 state;

    g->unk6 = 0;
    if (g->unk14 == 0) {
        e = &D_800EC410_game.gimmickEntries[g->watchEntry];
        state = e->state;
        if (state == 1) {
            g->state = state;
        } else {
            g->state = 0;
        }
    } else {
        g->state = 2;
    }
    return 0;
}
