#include "ctx.h"

typedef struct Unk8013D858 {
    u8 pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    u8 pad2E[0xAC - 0x2E];
    s16 unkAC;
    u8 padAE[0xCB - 0xAE];
    s8 unkCB;
} Unk8013D858;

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

extern Unk8013F2A0 D_8013F2A0[];

extern s32 func_8013D81C(Unk8013D858 *);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void func_8013D858(Unk8013D858 *arg0, s32 arg1, s16 arg2) {
    s32 idx;
    Unk8013F2A0 *p;
    s16 sn;
    s16 cs;

    idx = func_8013D81C(arg0);
    if (idx != -1) {
        p = &D_8013F2A0[idx];
        sn = func_8002FC40(arg0->unkAC);
        cs = func_8002FB70(arg0->unkAC);
        p->unk0 = arg0->unk24 + ((sn * arg2) >> 12);
        p->unk2 = arg0->unk28 - arg1;
        p->unk4 = arg0->unk2C + ((cs * arg2) >> 12);
        p->unk6 = sn / 48;
        p->unkA = cs / 48;
        p->unk8 = -0x28;
        p->unkC = p->unkC + 1;
        p->unkE = arg0->unkCB;
    }
}
