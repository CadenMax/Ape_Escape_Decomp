#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    char pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    char pad22[0x44 - 0x22];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[2];
    s16 unk60;
    char pad62[2];
    s16 unk64;
    char pad66[0x7F - 0x66];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Entry *unk88;
    char pad8C[2];
    u8 unk8E;
    u8 unk8F;
    char pad90[0x9A - 0x90];
    s16 unk9A;
    char pad9C[2];
    s16 unk9E;
    s16 unkA0;
    char padA2[2];
    s16 unkA4;
    char padA6[2];
    s16 unkA8;
    char padAA[2];
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
    char padB2[2];
    s32 unkB4;
    char padB8[0xC8 - 0xB8];
    u8 unkC8;
    char padC9[0xCD - 0xC9];
    u8 unkCD;
    char padCE[0xDC - 0xCE];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Actor;

extern u16 D_800AE9D0;
extern s32 D_8013F7F4[];

extern void func_80051E54(Actor *);
extern void func_80058658(Actor *, s32);
extern void func_8005868C(Actor *, s32);
extern void func_80058154(Actor *, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_80051DEC(Actor *);
extern s32 func_800585F0(Actor *, s32, s32, s32);
extern void func_8013D2B0(Actor *);
extern void func_80055480(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80056220(Actor *, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern s32 func_80055390(Actor *, s32);
extern void func_80056364(Actor *, s32);
extern s16 func_8002FC40(s32);
extern s16 func_8002FB70(s32);
extern void func_80057524(Actor *, s32, s32, s32, s32);
extern s32 func_8005830C(Actor *, s32);
extern s32 func_80058240(Actor *, s16, s32, s32, s32, s32, s32);

void func_8013D368(Actor *arg0) {
    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x5B;
        arg0->unk44 = 0x78;
        arg0->unk46 = 0x118;
        arg0->unkCD = 2;
        arg0->unk81 = 0xC;
        arg0->unkDC = 0xA;
        arg0->unkA8 = 0;
        arg0->unkC8 = 0;
        arg0->unk48 = 1;
        arg0->unk4A = -0x7DFD;
        arg0->unk80 = 1;
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[0].unk0;
        func_80051E54(arg0);
        func_80058658(arg0, 0);
        func_8005868C(arg0, 1);
        arg0->unk8E = 1;
        arg0->unkE0 &= ~0x40;
        arg0->unk8F = 0;
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    switch (arg0->unk80) {
    case 1:
        if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA4) != 0) {
            arg0->unk80 = 2;
            arg0->unkC8 = 6;
            arg0->unk8F = 0;
            func_80051DEC(arg0);
        }
        break;
    case 2:
        if (func_800585F0(arg0, 0x28, 0, 0) != 0) {
            arg0->unkAE = 0;
            func_8013D2B0(arg0);
            arg0->unk80 = 3;
        } else {
            func_80055480(arg0);
        }
        break;
    case 3:
        if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0) {
            Obj_PlaySE_80055424(arg0, D_8013F7F4[((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) & 1]);
        }
        func_80056220(arg0, 0x28);
        func_80055480(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && func_80055390(arg0, -0x1F4) != 0) {
            arg0->unk80 = 4;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[1].unk0;
            Obj_PlaySE_80055424(arg0, 0x98);
            arg0->unkA8 = 0x140;
        }
        break;
    case 4:
        if (arg0->unkA8 != 0) {
            arg0->unkA8 -= 10;
            if (arg0->unkA8 < 0) {
                arg0->unkA8 = 0;
            }
            func_80056220(arg0, arg0->unkA8 >> 3);
            func_80056364(arg0, 0x64);
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 3;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0].unk0;
            func_8013D2B0(arg0);
            arg0->unk60 = func_8002FC40(arg0->unkAC);
            arg0->unk64 = func_8002FB70(arg0->unkAC);
            Obj_Countdown_800558AC(arg0, 0x1E);
        }
        break;
    }
    if (arg0->unk80 != 1) {
        func_80057524(arg0, 5, -((arg0->unk60 * 25) >> 9), 0, -((arg0->unk64 * 25) >> 9));
        if (func_8005830C(arg0, 0) == 6) {
            func_80051E54(arg0);
            arg0->unk8F = 0x3C;
        }
        if (arg0->unk8F != 0) {
            if (--arg0->unk8F == 0) {
                func_80051DEC(arg0);
            }
        } else if (((arg0->unkE0 >> 2) & 1) == 0) {
            arg0->unkB4 = func_80058240(arg0, arg0->unk44 + 0x32, arg0->unk1C, arg0->unk1E, arg0->unk20, arg0->unk48, arg0->unk4A);
        }
    }
}
