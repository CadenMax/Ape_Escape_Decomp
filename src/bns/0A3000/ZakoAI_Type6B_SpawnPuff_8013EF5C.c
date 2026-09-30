#include "ctx.h"

typedef struct Unk8013EF5C {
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
} Unk8013EF5C;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

extern s32 ZakoAI_Type6B_FindFreePuff_8013EF20(void);
extern Unk8013EF5C D_80144A28_type6BPuffs[];

void ZakoAI_Type6B_SpawnPuff_8013EF5C(Vec3s *arg0, Vec3s *arg1, s8 arg2, s8 arg3) {
    s32 idx;
    Unk8013EF5C *p;

    idx = ZakoAI_Type6B_FindFreePuff_8013EF20();
    if (idx != -1) {
        p = &D_80144A28_type6BPuffs[idx];
        p->unk0 = arg0->x;
        p->unk2 = arg0->y;
        p->unk4 = arg0->z;
        p->unk8 = arg1->x;
        p->unkA = arg1->y;
        p->unkC = arg1->z;
        p->unk10 = 8;
        p->unk12 = arg2;
        p->unk13 = arg3;
    }
}
