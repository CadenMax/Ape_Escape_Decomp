#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Actor {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x44 - 0x30];
    s16 unk44;
    char pad46[0x5C - 0x46];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0x8F - 0x8C];
    u8 unk8F;
    char pad90[0x96 - 0x90];
    s16 unk96;
    char pad98[0xAA - 0x98];
    s16 unkAA;
    char padAC[0xC8 - 0xAC];
    u8 unkC8;
    char padC9[0xD4 - 0xC9];
    s16 unkD4;
    s16 unkD6;
    char padD8[0xE0 - 0xD8];
    union {
        u32 w;
        struct {
            u32 lo : 22;
            u32 b22 : 2;
            u32 hi : 8;
        } f;
    } unkE0;
} Actor;

extern s32 D_800EC2C8;
extern u16 D_800AE9D0;
extern u8 D_800B1D08[];

extern void func_8013ECE8(Actor *);
extern void func_80058154(Actor *, s16);
extern void func_8013E134(Actor *);
extern void func_8013EB3C(Actor *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_8013E22C(Actor *);
extern void func_800570F4(Actor *, s32);
extern void func_8005698C(Actor *);
extern void func_8013E2B0(Actor *, s32);
extern void func_8013E948(Actor *);
extern void func_8013EB00(Actor *);
extern void func_80051DEC(Actor *);
extern void func_8013E994(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013E8A0(Actor *);
extern s32 func_8013E7CC(Actor *, s32);
extern void func_8013E26C(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013E740(Actor *);
extern void func_8013DAC8(Actor *);
extern void func_80051EB8(Actor *, s32);
extern void func_8005218C(Actor *);
extern void func_8006EDD8(Vec3s *, s32, s32, s32);
extern void func_800702E4(Vec3s *, void *, s32, s32, s32);
extern void func_8013EC44(Actor *);

void func_8013EDBC(Actor *arg0) {
    Vec3s v;

    if (((arg0->unkE0.w >> 3) & 1) == 0) {
        func_8013ECE8(arg0);
        arg0->unkE0.w |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    func_8013E134(arg0);
    func_8013EB3C(arg0);
    switch (arg0->unk80) {
    case 1:
        if (Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 0x800) != 0 && D_800EC2C8 < arg0->unk28) {
            arg0->unk80 = 2;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            arg0->unkC8 = 15;
            arg0->unk96 = -0x70;
            arg0->unkAA = 0;
            func_8013E22C(arg0);
        }
        break;
    case 2:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
        func_8005698C(arg0);
        func_8013E2B0(arg0, 0);
        arg0->unk28 += arg0->unk96;
        arg0->unk96 += 7;
        if (arg0->unk96 >= 0) {
            arg0->unk80 = 3;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            func_8013E26C(arg0);
            Obj_PlaySE_80055424(arg0, 0x9F);
        }
        break;
    case 3:
        func_8013E948(arg0);
        func_8013E2B0(arg0, 1);
        func_8005698C(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013EB00(arg0);
            func_80051DEC(arg0);
        }
        break;
    case 4:
        func_8013E948(arg0);
        func_8013E2B0(arg0, 1);
        func_8005698C(arg0);
        func_8013E994(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 5;
            arg0->unk7F = 3;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 5:
        func_8013E948(arg0);
        func_8013E2B0(arg0, 1);
        func_8005698C(arg0);
        func_8013E8A0(arg0);
        break;
    case 6:
        func_8013E948(arg0);
        func_8013E2B0(arg0, 0);
        func_8013E7CC(arg0, 0x5A);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 7;
            if ((arg0->unkE0.w >> 6) & 1) {
                arg0->unk7F = 8;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            } else {
                arg0->unk7F = 5;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            }
        }
        break;
    case 7:
        func_8013E948(arg0);
        func_8013E2B0(arg0, 0);
        if (func_8013E7CC(arg0, 0x5A) != 0) {
            arg0->unk80 = 8;
            if ((arg0->unkE0.w >> 6) & 1) {
                arg0->unk7F = 9;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            } else {
                arg0->unk7F = 6;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            }
            func_8013E26C(arg0);
            Obj_PlaySE_80055424(arg0, 0x9F);
        }
        break;
    case 8:
        func_8013E948(arg0);
        func_8013E740(arg0);
        func_8013E2B0(arg0, 0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013EB00(arg0);
        }
        break;
    case 9:
        func_8013E2B0(arg0, 1);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013E8A0(arg0);
            arg0->unk8F = 0x3C;
        }
        break;
    case 10:
        arg0->unkE0.f.b22 = 1;
        arg0->unkD4 = (arg0->unkD4 + 3) % 0x1000;
        arg0->unkD6 = (arg0->unkD6 + 5) % 0x1000;
        if (arg0->unk88[arg0->unk7F].unk0 + 3 < arg0->unk5C) {
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        D_800AE9D0 = D_800AE9D0 * 5 + 1;
        if (((D_800AE9D0 >> 8) & 3) == 0) {
            func_8013E2B0(arg0, 0);
        }
        func_8013DAC8(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_80051EB8(arg0, 1);
            func_8005218C(arg0);
            Obj_PlaySE_80055424(arg0, 0x6E);
            v.x = arg0->unk24;
            v.y = arg0->unk28 - 200;
            v.z = arg0->unk2C;
            func_8006EDD8(&v, 0, 800, 8);
            v.y -= 0x80;
            func_800702E4(&v, D_800B1D08, 1, 8, 0);
        }
        break;
    }
    func_8013EC44(arg0);
}
