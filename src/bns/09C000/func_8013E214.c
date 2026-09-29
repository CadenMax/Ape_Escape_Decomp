#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    char pad0[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x60 - 0x5E];
    SVECTOR unk60;
    char pad68[0x7F - 0x68];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0x9A - 0x8C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    char padA2[0xA4 - 0xA2];
    s16 unkA4;
    char padA6[0xA8 - 0xA6];
    s16 unkA8;
    s16 unkAA;
    u16 unkAC;
    char padAE[0xB0 - 0xAE];
    s16 unkB0;
    char padB2[0xB4 - 0xB2];
    s32 unkB4;
    char padB8[0xC8 - 0xB8];
    u8 unkC8;
    u8 unkC9;
    s8 unkCA;
    char padCB[0xDC - 0xCB];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Actor;

extern void func_80051E54(Actor *);
extern void func_80058154(Actor *, s16);
extern void func_8013E1B4(Actor *);
extern void func_8005698C(Actor *);
extern s32 func_8005656C(Actor *, s32, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013DEEC(Actor *, s32);
extern void func_80051DEC(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013E05C(Actor *);
extern s32 func_8013DFEC(Actor *);
extern s32 func_80058240(Actor *, s32, s16, s16, s16, s32, s32);
extern void func_80051EB8(Actor *, s32);
extern void func_8005218C(Actor *);

void func_8013E214(Actor *a) {
    if (((a->unkE0 >> 3) & 1) == 0) {
        a->unkA0 = 0x32;
        a->unkB0 = 0x2D;
        a->unk44 = 0x78;
        a->unk46 = 0x96;
        a->unkC8 = 0;
        a->unkC9 = 0;
        a->unkDC = 1;
        a->unkE0 &= ~0x1000;
        a->unkE0 &= ~1;
        func_80051E54(a);
        a->unk7F = 2;
        a->unk80 = 1;
        a->unk5C = a->unk88[2].unk0;
        a->unkE0 |= 8;
    }
    func_80058154(a, a->unk44);
    func_8013E1B4(a);
    switch (a->unk80) {
    case 1:
        func_8005698C(a);
        if (!(a->unkE0 & 1)) {
            if (func_8005656C(a, a->unk9A, a->unk28, a->unk9E, a->unkA4) == 0) {
                a->unk80 = 2;
                Obj_Countdown_800558AC(a, 0x28);
                a->unkE0 |= 1;
            }
        }
        break;
    case 2:
        func_8005698C(a);
        func_8013DEEC(a, 1);
        if (a->unkC9 != 0) {
            if (--a->unkC9 == 1) {
                a->unk80 = 3;
                Obj_Countdown_800558AC(a, 8);
            }
        }
        break;
    case 3:
        func_8005698C(a);
        func_8013DEEC(a, 2);
        a->unkC8 = (8 - a->unkC9) / 2;
        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->unk80 = 4;
            a->unkC8 = 4;
            func_80051DEC(a);
            a->unkA8 = 0;
            a->unkAA = 0;
            a->unkE0 |= 0x10000;
            Obj_PlaySE_80055424(a, 0xB5);
            Obj_Countdown_800558AC(a, 0xF0);
        }
        break;
    case 4:
        func_8013E05C(a);
        func_8013DEEC(a, 2);
        if (func_8013DFEC(a) == 0) {
            a->unkB4 = func_80058240(a, 0xAA, a->unk24, a->unk28, a->unk2C, 1, 0x201);
            if (Obj_Countdown_800558AC(a, -1) == 0) {
                a->unk80 = 1;
                Obj_Countdown_800558AC(a, 0x28);
                a->unkC8 = 0;
                a->unk24 = a->unk9A;
                a->unk28 = a->unk9C;
                a->unk2C = a->unk9E;
                func_80051E54(a);
            }
        }
        break;
    case 5:
        break;
    case 6:
        func_8013DEEC(a, 2);
        if (a->unk5C >= a->unk88[a->unk7F].unk2) {
            func_80051EB8(a, 1);
            func_8005218C(a);
        }
        break;
    }
}
