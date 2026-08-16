#include "ctx.h"

typedef struct {
    u8 pad0[4];
    u16 unk4;
    u16 unk6;
    u8 pad8[0x12];
    u16 unk1A;
    u8 pad1C[0xC];
    s16 unk28;
    u8 pad2A[0x3C];
} Unk08B0;

typedef struct {
    u8 pad0[0x10];
    u8 *unk10;
    u8 pad14[0xC];
    u8 unk20;
    u8 pad21[0xFF];
} UnkF5B80;

typedef struct {
    u8 pad0[0x20];
    s32 unk20;
} UnkE1930;

typedef struct {
    s32 unk0;
    UnkE1930 *unk4;
    s32 unk8;
} UnkE1240;

typedef struct {
    u8 pad0[0xE];
    u8 unkE;
} UnkB4EA0;

extern Unk08B0 D_800E08B0[];
extern UnkF5B80 D_800F5B80[];
extern UnkE1240 D_800E1240[];
extern UnkE1930 *D_800E1930;
extern UnkB4EA0 *D_800B4EA0;
extern u8 *D_800E1934;

extern s16 func_800A0B44(s32, s32);

void func_800A09E0(u16 arg0) {
    UnkF5B80 *f;
    Unk08B0 *base;
    Unk08B0 *e;
    s32 off;

    f = D_800F5B80;
    base = D_800E08B0;
    e = &base[arg0];
    f += e->unk6;
    if (e->unk1A != 0) {
        D_800E1930 = D_800E1240[f->unk20].unk4;
        D_800B4EA0 = (UnkB4EA0 *)((u8 *)D_800E1240[f->unk20].unk4 + D_800E1930->unk20 + (e->unk4 * 16 + 16));
    } else {
        D_800B4EA0 = (UnkB4EA0 *)(f->unk10 + (e->unk4 * 16 + 16));
    }
    D_800E08B0[arg0].unk28 = D_800B4EA0->unkE;
    off = arg0 * 16;
    *(s16 *)(D_800E1934 + off) = func_800A0B44(arg0, 0);
    *(s16 *)(D_800E1934 + off + 2) = func_800A0B44(arg0, 1);
}
