#include "ctx.h"

typedef struct Rec {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 padA;
} Rec;

typedef struct Node {
    u32 *unk0;
    u8 pad4[0xC];
    s16 unk10;
    s16 unk12;
    s16 unk14;
    u16 unk16;
    u8 pad18[4];
    s32 unk1C;
} Node;

typedef struct Item {
    u8 pad0[0x18];
    u32 *unk18;
    u8 pad1C[0x5C - 0x1C];
    s16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x70 - 0x66];
    s16 unk70;
    s16 unk72;
    u32 *unk74;
    u8 pad78[0x88 - 0x78];
} Item;

typedef struct Main {
    u8 pad0[0x822C];
    u32 *unk822C;
    Rec *unk8230;
    u8 pad8234[0x8288 - 0x8234];
    s32 unk8288;
} Main;

extern Main D_800EC410;
extern Node *D_800B4E24;
extern Item D_8013B730[];

extern void Ground_SetData_800433A0(s32);
extern Node *Mem_Smalloc_8008C17C(s32);
extern void func_80015C54(Node *, u32 *);
extern void func_80015AE0(Item *, u32 *);

s32 func_80138138(s32 n) {
    u32 *base = (u32 *)0x80154000;
    u32 *q;
    s32 i;
    Node *nd;
    Node *arr;

    D_800EC410.unk822C = base + (u16)base[11];
    D_800EC410.unk8230 = (Rec *)(base + (u16)base[12] + 1);
    D_800EC410.unk8288 = *(base + (u16)base[12]);
    Ground_SetData_800433A0(0);
    D_800B4E24 = arr = Mem_Smalloc_8008C17C((D_800EC410.unk8288 + 1) << 5);
    for (i = 0; i < D_800EC410.unk8288; i++) {
        D_800B4E24[i].unk10 = D_800EC410.unk8230[i].unk4;
        D_800B4E24[i].unk14 = D_800EC410.unk8230[i].unk8;
        D_800B4E24[i].unk12 = D_800EC410.unk8230[i].unk6;
        D_800B4E24[i].unk16 = 0;
        func_80015C54(&D_800B4E24[i], D_800EC410.unk822C + (u16)D_800EC410.unk822C[D_800EC410.unk8230[i].unk0 + 1]);
        nd = (Node *)((i << 5) + (u32)D_800B4E24);
        nd->unk1C = D_800EC410.unk8230[i].unk2;
        *nd->unk0 &= 0xFFFF1FFF;
        nd->unk16 = 0xFFFF;
    }
    for (i = 0; i < n; i++) {
        func_80015AE0(&D_8013B730[i], base + (u16)base[i + 1]);
        q = (u32 *)(((u16)base[i + 6] << 2) + (u32)base);
        D_8013B730[i].unk18 = q + *q + 1;
        D_8013B730[i].unk74 = base + (u16)base[i + 6] + 1;
        D_8013B730[i].unk5C = 0;
        D_8013B730[i].unk5E = 0;
        D_8013B730[i].unk70 = 0;
        D_8013B730[i].unk72 = 0;
        D_8013B730[i].unk60 = 0;
        D_8013B730[i].unk62 = 0;
        D_8013B730[i].unk64 = -0x1000;
    }
    return 0;
}
