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

s32 Gimmick_BarrierFlagInit_801423C8(Obj *arg0) {
    s32 temp;
    SpawnEntry *e;

    e = (SpawnEntry *)((u32)D_800EC410_game.spawnEntries + arg0->unk8 * sizeof(SpawnEntry));
    temp = e->state;
    if (temp == 1) {
        arg0->unk2 = temp;
        D_800AFB02_barrierFlag = temp;
    } else {
        arg0->unk2 = 0;
        D_800AFB02_barrierFlag = 0;
    }
    arg0->unk6 = 0;
    return 0;
}
