#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Foo {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Foo;

extern Game D_800EC410_game;

s32 Gimmick_CamOnTriggerInit_8013D950(Foo *e) {
    s32 state;
    SpawnEntry *trigger;

    e->unk6 = 0;
    trigger = D_800EC410_game.spawnEntries + e->unk8;
    state = trigger->state;
    if (state == 1) {
        e->unk2 = state;
    } else {
        e->unk2 = 0;
    }
    return 0;
}
