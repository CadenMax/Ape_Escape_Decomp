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

void ZakoAI_Type1A_SpawnShot_8013DC78(SVECTOR *from, SVECTOR *to, s8 arg2) {
    s32 idx;
    Effect *shot;

    idx = ZakoAI_Type1A_FindFreeShot_8013DC3C();
    if (idx != -1) {
        shot = &D_80141418_type1AShots[idx];
        shot->unk0 = from->vx;
        shot->unk2 = from->vy;
        shot->unk4 = from->vz;
        shot->unk8 = to->vx;
        shot->unkA = to->vy;
        shot->unkC = to->vz;
        shot->unk10 = 6;
        shot->unk12 = arg2;
    }
}
