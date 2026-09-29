#include "ctx.h"

typedef struct {
    s16 unk0;
    s16 unk2;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    s16 unkC;
    s16 unkE;
    s16 unk10;
    s16 unk12;
    s16 unk14;
    s16 unk16;
} Struct18;

typedef struct {
    u16 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    u16 unkA;
    u16 unkC;
    s16 unkE;
    u8 pad[0x38 - 0x10];
} Struct38;

typedef struct {
    u8 pad[0x10];
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u8 pad2[0x20 - 0x16];
} Struct20;

typedef struct {
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} StructEC2A0;

typedef struct {
    u8 pad[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    u8 pad2[0x70 - 0x30];
    s32 unk70;
} StructF5AE0;

typedef struct {
    u8 pad[0x8214];
    Struct38 *unk8214;
    u8 pad2[0x10];
    Struct18 *unk8228;
} StructEC410;

extern Struct20 *D_800B4E24;
extern StructEC2A0 D_800EC2A0_player;
extern StructF5AE0 D_800F5AE0_rcCar;
extern StructEC410 D_800EC410;

extern s32 func_800909FC(Struct38 *, s32, s32, s32);
extern void func_800476B0(s16, s16, s16);

s32 func_80094CF0(s32 arg0, s16 arg1, s16 arg2, s16 arg3) {
    Struct18 *e;
    Struct38 *p;
    s16 dx;
    s16 dy;
    s16 dz;

    dx = arg1;
    dy = arg2;
    dz = arg3;

    if (arg0 < 0) {
        return 0;
    }

    e = &D_800EC410.unk8228[arg0];
    p = &D_800EC410.unk8214[e->unk4];

    if (func_800909FC(p, D_800EC2A0_player.unk24, D_800EC2A0_player.unk28, D_800EC2A0_player.unk2C) != 0) {
        D_800EC2A0_player.unk24 += arg1;
        D_800EC2A0_player.unk28 += arg2;
        D_800EC2A0_player.unk2C += arg3;
        func_800476B0(arg1, arg2, arg3);
    }

    if (D_800F5AE0_rcCar.unk70 != 0) {
        if (func_800909FC(p, D_800F5AE0_rcCar.unk24, D_800F5AE0_rcCar.unk28, D_800F5AE0_rcCar.unk2C) != 0) {
            D_800F5AE0_rcCar.unk24 += arg1;
            D_800F5AE0_rcCar.unk28 += arg2;
            D_800F5AE0_rcCar.unk2C += arg3;
        }
    }

    p->unk0 += dx;
    p->unk2 += dy;
    p->unk4 += dz;

    if (p->unkE >= 0) {
        D_800B4E24[p->unkE].unk10 += dx;
        D_800B4E24[p->unkE].unk12 += dy;
        D_800B4E24[p->unkE].unk14 += dz;
    }

    if (e->unk0 == 0xB && e->unkA >= 0) {
        func_80094CF0(e->unkA, dx, dy, dz);
    }

    return 0;
}
