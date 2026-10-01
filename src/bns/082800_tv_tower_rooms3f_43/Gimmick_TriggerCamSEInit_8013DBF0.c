#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Actor {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s32 unkC;
    s32 unk10;
    s16 unk14;
    s16 unk16;
} Actor;

extern Game D_800EC410_game;

s32 Gimmick_TriggerCamSEInit_8013DBF0(Actor *g) {
    SpawnEntry *e;
    s32 state;

    g->unk6 = 0;
    if (g->unk14 == 0) {
        e = &D_800EC410_game.spawnEntries[g->unk8];
        state = e->state;
        if (state == 1) {
            g->unk2 = state;
        } else {
            g->unk2 = 0;
        }
    } else {
        g->unk2 = 2;
    }
    return 0;
}
