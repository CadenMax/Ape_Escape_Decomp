#include "ctx.h"

typedef struct Thing {
    u8 pad0[0xA];
    u16 unkA;
    u16 unkC;
    u16 unkE;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
} Thing;

typedef struct Ctl {
    u8 pad0[8];
    Thing *unk8;
    u8 pad_C[0x38 - 0xC];
    u8 unk38;
} Ctl;

typedef struct Big {
    u8 pad0[0x8100];
    u32 unk8100;
} Big;

extern Ctl D_800E6990_cameraCtl;
extern Big D_800EC410;

void func_800476B0(s32 arg0, s32 arg1, s32 arg2) {
    Thing *p = D_800E6990_cameraCtl.unk8;

    if (D_800E6990_cameraCtl.unk38 != 1 && !(D_800EC410.unk8100 & 1)) {
        p->unkA += arg0;
        p->unkC += arg1;
        p->unkE += arg2;
        p->unk12 += arg0;
        p->unk14 += arg1;
        p->unk16 += arg2;
    }
}
