#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg {
    s16 type;                           // 0x00 SpawnEntry.type
    s16 state;                          // 0x02 SpawnEntry.state
    s16 roomObj;                        // 0x04 SpawnEntry.roomObj
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts event camera 3
} Arg;

extern Game D_800EC410_game;
extern void EventCam_Start_8004D3BC(s32);

s32 Gimmick_CamOnTriggerUpdate_8013EF7C(Arg *g) {
    s32 state;
    SpawnEntry *e;

    if (g->state == 0) {
        e = (SpawnEntry *)((u8 *)D_800EC410_game.gimmickEntries + g->watchEntry * sizeof(SpawnEntry));
        state = e->state;
        if (state == 1) {
            g->state = state;
            EventCam_Start_8004D3BC(3);
            g->unk6 = 0;
            D_800EC410_game.freezeFlags = 7;
        }
    }
    return 0;
}
