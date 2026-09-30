#include "ctx.h"

typedef struct {
    s32 unk0;
    s32 unk4;
    u8 unk8;
    u8 unk9;
    u8 unkA;
    u8 unkB;
} Entry;

typedef struct {
    u8 pad0[0x30];
    s32 unk30;
    u8 pad34[0xC];
    s16 unk40;
} Ctl;

extern Entry D_800A8610_xaTracks[];
extern u8 D_800E3994[];

extern s32 Sound_SetCDVolume_80086320(s32);
extern void Cd_Queue_80012360(s32, u8 *, u8 *, s32);
extern void func_80025C80(s32, u8 *);

s32 Cd_PlayXA_80011F6C(s32 arg0) {
    u8 sp10[8];
    u8 sp18[8];
    u8 sp20[8];
    Entry *e;
    s32 m;
    Ctl *c;

    switch (D_800A8610_xaTracks[arg0].unkA & 0xC) {
    case 4:
        m = 0;
        break;
    case 8:
        m = 1;
        break;
    default:
        m = -1;
        break;
    }
    Sound_SetCDVolume_80086320(m);
    Cd_Queue_80012360(0xB, 0, D_800E3994, 0);
    sp10[0] = D_800A8610_xaTracks[arg0].unk8;
    sp10[1] = D_800A8610_xaTracks[arg0].unk9;
    Cd_Queue_80012360(0xD, sp10, D_800E3994, 0);
    sp20[0] = 0x48;
    if (D_800A8610_xaTracks[arg0].unkA & 1) {
        sp20[0] = 0xC8;
    }
    Cd_Queue_80012360(0xE, sp20, D_800E3994, 0);
    func_80025C80(D_800A8610_xaTracks[arg0].unk0, sp18);
    Cd_Queue_80012360(0xC, 0, D_800E3994, 0);
    Cd_Queue_80012360(1, 0, D_800E3994, 0);
    Cd_Queue_80012360(0x1B, sp18, D_800E3994, 0);
    Cd_Queue_80012360(0xB, 0, D_800E3994, 0);
    Cd_Queue_80012360(9, 0, D_800E3994, 0);
    c = (Ctl *)(D_800E3994 - 0x44);
    c->unk40 = arg0;
    c->unk30 = D_800A8610_xaTracks[arg0].unk0;
    return 0;
}
