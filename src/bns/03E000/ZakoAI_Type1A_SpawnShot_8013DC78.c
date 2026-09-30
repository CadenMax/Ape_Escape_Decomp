#include "ctx.h"

typedef struct Effect {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s8  unk10;
    s8  unk11;
    s8  unk12;
    s8  unk13;
} Effect;

extern Effect D_80141418_type1AShots[];
extern s32 ZakoAI_Type1A_FindFreeShot_8013DC3C(void);

void ZakoAI_Type1A_SpawnShot_8013DC78(SVECTOR *arg0, SVECTOR *arg1, s8 arg2) {
    s32 idx;
    Effect *e;

    idx = ZakoAI_Type1A_FindFreeShot_8013DC3C();
    if (idx != -1) {
        e = &D_80141418_type1AShots[idx];
        e->unk0 = arg0->vx;
        e->unk2 = arg0->vy;
        e->unk4 = arg0->vz;
        e->unk8 = arg1->vx;
        e->unkA = arg1->vy;
        e->unkC = arg1->vz;
        e->unk10 = 6;
        e->unk12 = arg2;
    }
}
