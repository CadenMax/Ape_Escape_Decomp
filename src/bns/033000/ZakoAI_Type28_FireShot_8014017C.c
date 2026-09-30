#include "ctx.h"
#include "zako.h"

typedef struct Thing {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
} Thing;

extern Thing D_801411A0_type28Shots[];
extern s32 ZakoAI_Type28_FindFreeShot_80140140(void);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type28_FireShot_8014017C(Zako *ent, s32 arg1, s16 arg2) {
    s32 idx;
    Thing *p;
    s16 c;
    s16 s;

    idx = ZakoAI_Type28_FindFreeShot_80140140();
    if (idx != -1) {
        p = &D_801411A0_type28Shots[idx];
        c = func_8002FC40(ent->heading);
        s = func_8002FB70(ent->heading);
        p->unk0 = ent->posX + ((c * arg2) >> 12);
        p->unk2 = ent->posY - arg1;
        p->unk4 = ent->posZ + ((s * arg2) >> 12);
        p->unk6 = c / 48;
        p->unkA = s / 48;
        p->unk8 = -0x28;
        p->unkC = p->unkC + 1;
        p->unkE = ent->slot;
    }
}
