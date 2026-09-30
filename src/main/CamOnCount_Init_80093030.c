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

s32 CamOnCount_Init_80093030(Unk93030 *arg0) {
    SpawnEntry *p;

    arg0->unk6 = 0;
    if (arg0->unk14 == 0) {
        p = D_800EC410_game.spawnEntries + arg0->unk8;
        if (p->count < arg0->unkA) {
            arg0->unk2 = 0;
        } else {
            arg0->unk2 = 2;
        }
    } else {
        arg0->unk2 = 2;
    }
    return 0;
}
