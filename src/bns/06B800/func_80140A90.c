#include "ctx.h"

typedef struct Ent {
    char pad0[0x24];
    u16 unk24;
    u16 pad26;
    u16 unk28;
    u16 pad2A;
    u16 unk2C;
    char pad2E[0xAC - 0x2E];
    s16 unkAC;
    char padAE[0xCB - 0xAE];
    u8 unkCB;
} Ent;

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

extern Blk D_801440F0[];
extern s32 func_80140A54(void);
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void func_80140A90(Ent *ent, s32 arg1, s16 arg2) {
    Blk *b;
    s16 sn;
    s16 cs;
    s32 idx;

    idx = func_80140A54();
    if (idx != -1) {
        b = &D_801440F0[idx];
        sn = func_8002FC40(ent->unkAC);
        cs = func_8002FB70(ent->unkAC);
        b->unk0 = ent->unk24 + ((sn * arg2) >> 12);
        b->unk2 = ent->unk28 - arg1;
        b->unk4 = ent->unk2C + ((cs * arg2) >> 12);
        b->unk6 = sn / 48;
        b->unkA = cs / 48;
        b->unk8 = -0x28;
        b->unkC = b->unkC + 1;
        b->unkE = (s8)ent->unkCB;
    }
}
