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
extern s16 D_800AFB02_barrierFlag;

s32 Gimmick_BarrierFlagInit_801423C8(Obj *self) {
    s32 st;
    SpawnEntry *e;

    e = (SpawnEntry *)((u32)D_800EC410_game.spawnEntries + self->unk8 * sizeof(SpawnEntry));
    st = e->state;
    if (st == 1) {
        self->unk2 = st;
        D_800AFB02_barrierFlag = st;
    } else {
        self->unk2 = 0;
        D_800AFB02_barrierFlag = 0;
    }
    self->unk6 = 0;
    return 0;
}
