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

void ZakoAI_Type28_FireShot_8014017C(Zako *z, s32 height, s16 reach) {
    s32 idx;
    Thing *shot;
    s16 c;
    s16 s;

    idx = ZakoAI_Type28_FindFreeShot_80140140();
    if (idx != -1) {
        shot = &D_801411A0_type28Shots[idx];
        c = func_8002FC40(z->heading);
        s = func_8002FB70(z->heading);
        shot->unk0 = z->posX + ((c * reach) >> 12);
        shot->unk2 = z->posY - height;
        shot->unk4 = z->posZ + ((s * reach) >> 12);
        shot->unk6 = c / 48;
        shot->unkA = s / 48;
        shot->unk8 = -0x28;
        shot->unkC = shot->unkC + 1;
        shot->unkE = z->slot;
    }
}
