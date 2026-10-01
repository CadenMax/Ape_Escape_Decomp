#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Unk93030 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
} Unk93030;

extern Game D_800EC410_game;

s32 CamOnTrigger_Init_80093184(Unk93030 *e) {
    SpawnEntry *target;
    s32 st;

    e->unk6 = 0;
    if (e->unk14 == 0) {
        target = D_800EC410_game.spawnEntries + e->unk8;
        st = target->state;
        if (st == 1) {
            e->unk2 = st;
        } else {
            e->unk2 = 0;
        }
    } else {
        e->unk2 = 1;
    }
    return 0;
}
