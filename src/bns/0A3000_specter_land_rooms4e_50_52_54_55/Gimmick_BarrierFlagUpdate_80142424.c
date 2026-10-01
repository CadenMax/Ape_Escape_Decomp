#include "ctx.h"
#include "game.h"
#include "roomobj.h"

typedef struct Arg0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
} Arg0;

extern Game D_800EC410_game;
extern s16 D_800AFB02_barrierFlag;

s32 Gimmick_BarrierFlagUpdate_80142424(Arg0 *self) {
    Arg0 *p = self;
    SpawnEntry *e;
    s32 st;

    if (p->unk2 == 0) {
        e = D_800EC410_game.spawnEntries + p->unk8;
        st = e->state;
        if (st == 1) {
            p->unk2 = st;
            D_800AFB02_barrierFlag = st;
        }
    }
    return 0;
}
