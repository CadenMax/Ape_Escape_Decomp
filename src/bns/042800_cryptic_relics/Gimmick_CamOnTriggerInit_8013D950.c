#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Foo {
    s16 unk0;
    s16 state;                          // 0x02 SpawnEntry.state
    s16 unk4;
    s16 unk6;
    s16 watchEntry;                     // spawn entry whose state 1 starts the event camera
} Foo;

extern Game D_800EC410_game;

s32 Gimmick_CamOnTriggerInit_8013D950(Foo *e) {
    s32 state;
    SpawnEntry *trigger;

    e->unk6 = 0;
    trigger = D_800EC410_game.gimmickEntries + e->watchEntry;
    state = trigger->state;
    if (state == 1) {
        e->state = state;
    } else {
        e->state = 0;
    }
    return 0;
}
