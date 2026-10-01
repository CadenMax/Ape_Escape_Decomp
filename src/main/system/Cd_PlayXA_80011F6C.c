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
extern u8 D_800E3994_cdResult[];

extern s32 Sound_SetCDVolume_80086320(s32);
extern void Cd_Queue_80012360(s32, u8 *, u8 *, s32);
extern void func_80025C80(s32, u8 *);

s32 Cd_PlayXA_80011F6C(s32 track) {
    u8 filter[8];
    u8 pos[8];
    u8 mode[8];
    Entry *e;
    s32 vol;
    Ctl *c;

    switch (D_800A8610_xaTracks[track].unkA & 0xC) {
    case 4:
        vol = 0;
        break;
    case 8:
        vol = 1;
        break;
    default:
        vol = -1;
        break;
    }
    Sound_SetCDVolume_80086320(vol);
    Cd_Queue_80012360(0xB, 0, D_800E3994_cdResult, 0);
    filter[0] = D_800A8610_xaTracks[track].unk8;
    filter[1] = D_800A8610_xaTracks[track].unk9;
    Cd_Queue_80012360(0xD, filter, D_800E3994_cdResult, 0);
    mode[0] = 0x48;
    if (D_800A8610_xaTracks[track].unkA & 1) {
        mode[0] = 0xC8;
    }
    Cd_Queue_80012360(0xE, mode, D_800E3994_cdResult, 0);
    func_80025C80(D_800A8610_xaTracks[track].unk0, pos);
    Cd_Queue_80012360(0xC, 0, D_800E3994_cdResult, 0);
    Cd_Queue_80012360(1, 0, D_800E3994_cdResult, 0);
    Cd_Queue_80012360(0x1B, pos, D_800E3994_cdResult, 0);
    Cd_Queue_80012360(0xB, 0, D_800E3994_cdResult, 0);
    Cd_Queue_80012360(9, 0, D_800E3994_cdResult, 0);
    c = (Ctl *)(D_800E3994_cdResult - 0x44);
    c->unk40 = track;
    c->unk30 = D_800A8610_xaTracks[track].unk0;
    return 0;
}
