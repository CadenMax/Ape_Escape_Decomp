#include "ctx.h"
#include "zako.h"

typedef struct Unk8013F2A0 {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    u8 pad10[4];
} Unk8013F2A0;

extern Unk8013F2A0 D_8013F2A0_type28Shots[];

extern s32 ZakoAI_Type28_FindFreeShot_8013D81C(Zako *);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type28_FireShot_8013D858(Zako *arg0, s32 arg1, s16 arg2) {
    s32 idx;
    Unk8013F2A0 *p;
    s16 sn;
    s16 cs;

    idx = ZakoAI_Type28_FindFreeShot_8013D81C(arg0);
    if (idx != -1) {
        p = &D_8013F2A0_type28Shots[idx];
        sn = func_8002FC40(arg0->heading);
        cs = func_8002FB70(arg0->heading);
        p->unk0 = arg0->posX + ((sn * arg2) >> 12);
        p->unk2 = arg0->posY - arg1;
        p->unk4 = arg0->posZ + ((cs * arg2) >> 12);
        p->unk6 = sn / 48;
        p->unkA = cs / 48;
        p->unk8 = -0x28;
        p->unkC = p->unkC + 1;
        p->unkE = arg0->slot;
    }
}
