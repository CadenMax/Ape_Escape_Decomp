#include "ctx.h"
#include "zako.h"

typedef struct Blk {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s32 unk10;
} Blk;

extern Blk D_801440F0_type28Shots[];
extern s32 ZakoAI_Type28_FindFreeShot_80140A54(void);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type28_FireShot_80140A90(Zako *ent, s32 arg1, s16 arg2) {
    Blk *b;
    s16 sn;
    s16 cs;
    s32 idx;

    idx = ZakoAI_Type28_FindFreeShot_80140A54();
    if (idx != -1) {
        b = &D_801440F0_type28Shots[idx];
        sn = func_8002FC40(ent->heading);
        cs = func_8002FB70(ent->heading);
        b->unk0 = ent->posX + ((sn * arg2) >> 12);
        b->unk2 = ent->posY - arg1;
        b->unk4 = ent->posZ + ((cs * arg2) >> 12);
        b->unk6 = sn / 48;
        b->unkA = cs / 48;
        b->unk8 = -0x28;
        b->unkC = b->unkC + 1;
        b->unkE = (s8)ent->slot;
    }
}
