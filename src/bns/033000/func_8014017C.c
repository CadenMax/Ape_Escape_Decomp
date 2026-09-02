#include "ctx.h"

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

typedef struct Ent {
    u8 pad0[0x24];
    u16 unk24;
    u8 pad26[0x28 - 0x26];
    u16 unk28;
    u8 pad2A[0x2C - 0x2A];
    u16 unk2C;
    u8 pad2E[0xAC - 0x2E];
    s16 unkAC;
    u8 padAE[0xCB - 0xAE];
    s8 unkCB;
} Ent;

extern Thing D_801411A0[];
extern s32 func_80140140(void);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void func_8014017C(Ent *ent, s32 arg1, s16 arg2) {
    s32 idx;
    Thing *p;
    s16 c;
    s16 s;

    idx = func_80140140();
    if (idx != -1) {
        p = &D_801411A0[idx];
        c = func_8002FC40(ent->unkAC);
        s = func_8002FB70(ent->unkAC);
        p->unk0 = ent->unk24 + ((c * arg2) >> 12);
        p->unk2 = ent->unk28 - arg1;
        p->unk4 = ent->unk2C + ((s * arg2) >> 12);
        p->unk6 = c / 48;
        p->unkA = s / 48;
        p->unk8 = -0x28;
        p->unkC = p->unkC + 1;
        p->unkE = ent->unkCB;
    }
}
