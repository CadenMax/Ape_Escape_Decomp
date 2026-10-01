#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Obj {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Obj;

extern Game D_800EC410_game;

s32 Gimmick_CamOnTriggerInit_8013EF2C(Obj *g) {
    SpawnEntry *e;
    s32 state;

    e = D_800EC410_game.spawnEntries + g->unk8;
    state = e->state;
    if (state == 1) {
        g->unk2 = state;
    } else {
        g->unk2 = 0;
    }
    return 0;
}
