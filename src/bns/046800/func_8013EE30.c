#include "ctx.h"

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    char pad26[2];
    u16 unk28;
    char pad2A[2];
    u16 unk2C;
    char pad2E[0xAC - 0x2E];
    s16 unkAC;
    char padAE[0xCB - 0xAE];
    s8 unkCB;
} Actor;

typedef struct Entry {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u16 unkC;
    s16 unkE;
    s32 unk10;
} Entry;

extern Entry D_80141758[];
extern s32 func_8013EDF4(void);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);

void func_8013EE30(Actor *actor, s32 arg1, s16 arg2) {
    Entry *e;
    s32 idx;
    s16 sn;
    s16 cs;

    idx = func_8013EDF4();
    if (idx != -1) {
        e = &D_80141758[idx];
        sn = func_8002FC40(actor->unkAC);
        cs = func_8002FB70(actor->unkAC);
        e->unk0 = actor->unk24 + ((sn * arg2) >> 12);
        e->unk2 = actor->unk28 - arg1;
        e->unk4 = actor->unk2C + ((cs * arg2) >> 12);
        e->unk6 = sn / 48;
        e->unkA = cs / 48;
        e->unk8 = -0x28;
        e->unkC = e->unkC + 1;
        e->unkE = actor->unkCB;
    }
}
