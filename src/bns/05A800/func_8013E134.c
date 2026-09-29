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
    char pad48[0x5C - 0x48];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    char pad83[0x88 - 0x83];
    Entry *unk88;
    char pad8C[0x8F - 0x8C];
    u8 unk8F;
    char pad90[0x94 - 0x90];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u16 unk9A;
    s16 unk9C;
    u16 unk9E;
    s16 unkA0;
    char padA2[0xA4 - 0xA2];
    s16 unkA4;
    s16 unkA6;
    char padA8[0xAE - 0xA8];
    s16 unkAE;
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    u8 unkC9;
    char padCA[0xCD - 0xCA];
    u8 unkCD;
    char padCE[0xD4 - 0xCE];
    s16 unkD4;
    char padD6[0xDC - 0xD6];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    union {
        u32 w;
        struct {
            u32 b0 : 12;
            u32 b12 : 1;
            u32 b13 : 8;
            u32 b21 : 1;
            u32 b22 : 2;
            u32 hi : 8;
        } f;
    } unkE0;
} Actor;

extern void func_80051E54(Actor *);
extern void func_8013D77C();
extern void func_80058154(Actor *, s16);
extern s32 func_8013E058(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern void func_8013DD94(Actor *);
extern void func_8013DC70(s16, s16, s16);
extern void func_80051DEC(Actor *);
extern void func_8005698C(Actor *);
extern void func_800570F4(Actor *, s32);
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern s32 func_8013DBF4(Actor *);
extern void func_8013DE4C(Actor *);
extern void func_8013DE84(Actor *);
extern s32 func_80055C9C(Actor *, s32);
extern void func_80055480(Actor *);
extern void func_8013E004(Actor *);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern void func_80052058(Actor *, s32);
extern void func_80052154(Actor *, s32);

void func_8013E134(Actor *arg0) {
    s16 y;
    s32 z;
    s32 n;

    if (((arg0->unkE0.w >> 3) & 1) == 0) {
        arg0->unkA0 = 0x46;
        arg0->unkB0 = 0xB6;
        arg0->unkCD = 2;
        arg0->unk46 = 0x104;
        arg0->unk44 = 0x5A;
        arg0->unk81 = 12;
        arg0->unkDC = 10;
        arg0->unkE0.f.b21 = 1;
        arg0->unkC8 = 0;
        arg0->unkE0.f.b12 = 0;
        func_80051E54(arg0);
        func_8013D77C();
        arg0->unk7F = 9;
        arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        arg0->unkE0.w |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unk82 != 0) {
        if (arg0->unk81 == 0 && arg0->unk7F == 2 && arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 5) {
            arg0->unk7F = 3;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            arg0->unkE0.w &= ~0x200000;
        }
        return;
    }
    if (func_8013E058(arg0) != 0) {
        return;
    }
    switch (arg0->unk80) {
    case 1:
        arg0->unkC8 = 0;
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA4) != 0) {
            arg0->unk80 = 2;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0 + 15;
            func_8013DD94(arg0);
            func_8013DC70(arg0->unk24, arg0->unk28, arg0->unk2C);
            func_80051DEC(arg0);
            arg0->unkC8 = 5;
        }
        break;
    case 2:
        func_8005698C(arg0);
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
        y = func_80056C78(arg0, 0, 0, 0);
        arg0->unk96 += 14;
        arg0->unk28 += arg0->unk96;
        if (arg0->unk28 >= y) {
            arg0->unk28 = y;
            Obj_PlaySE_80055424(arg0, 0xB4);
            if (func_8013DBF4(arg0) == 0) {
                arg0->unk80 = 7;
                Obj_Countdown_800558AC(arg0, 0x1E);
            }
        }
        break;
    case 3:
        if (arg0->unk7F == 4) {
            if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 14) {
                Obj_PlaySE_80055424(arg0, 0x68);
            }
            if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2 - 0x17) {
                arg0->unk7F = 5;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                Obj_PlaySE_80055424(arg0, 0xB4);
            }
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            switch (arg0->unk7F) {
            case 5:
                arg0->unk80 = 4;
                arg0->unk7F = 6;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                Obj_Countdown_800558AC(arg0, 0x3C);
                arg0->unk8F = 0;
                break;
            case 7:
                arg0->unk80 = 5;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                Obj_Countdown_800558AC(arg0, 0x2D);
                break;
            }
        }
        break;
    case 4:
        func_8013DE4C(arg0);
        if (arg0->unkC9 % 10 == 0 && !((arg0->unkE0.w >> 2) & 1)) {
            func_8013DE84(arg0);
        }
        func_8005698C(arg0);
        if (arg0->unk8F >= 3) {
            if (arg0->unk5C < arg0->unk88[arg0->unk7F].unk2) {
                break;
            }
            arg0->unk80 = 3;
            arg0->unk7F = 7;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        Obj_Countdown_800558AC(arg0, -1);
        break;
    case 5:
        if (func_80055C9C(arg0, 0x32) != 0) {
            func_80055480(arg0);
            func_8013E004(arg0);
        } else {
            arg0->unk80 = 9;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            Obj_TurnToward_8005687C(arg0, arg0->unk9A - arg0->unk24, arg0->unk9E - arg0->unk2C, 0, 0x1000);
            arg0->unk96 = arg0->unkA6 * -7 / 100;
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 6;
            arg0->unk7F = 9;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 9:
        if (arg0->unkC9 != 0) {
            arg0->unkC9--;
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk0 + 15) {
            func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
            if (arg0->unkAE == 0) {
                arg0->unk96 += 7;
                Obj_ApplyVelocity_80055510(arg0);
                y = func_80056C78(arg0, 0, 0, 0);
                if (arg0->unk28 >= y) {
                    arg0->unk28 = y;
                    arg0->unk98 = 0;
                    arg0->unk96 = 0;
                    arg0->unk94 = 0;
                    arg0->unk80 = 5;
                    arg0->unk7F = 0;
                    arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                    Obj_PlaySE_80055424(arg0, 0xB4);
                }
            }
        }
        break;
    case 6:
        func_8005698C(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            n = arg0->unk7F + 1;
            if (n >= 15) {
                arg0->unk80 = 8;
                arg0->unk7F = 4;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                func_80051E54(arg0);
            } else {
                arg0->unk7F = n;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                if (n == 10 || n == 13) {
                    arg0->unk80 = 7;
                    Obj_Countdown_800558AC(arg0, 0x1E);
                }
            }
        }
        break;
    case 7:
        func_8005698C(arg0);
        if (func_8013DBF4(arg0) == 0 && Obj_Countdown_800558AC(arg0, -1) == 0 && arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 6;
            arg0->unk7F++;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 8:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2 - 0x17) {
            func_8013DC70(arg0->unk24, arg0->unk28, arg0->unk2C);
            arg0->unk80 = 1;
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    case 11:
        z = func_80056C78(arg0, 0, 0, 0);
        arg0->unk28 += arg0->unk96;
        arg0->unk96 += 14;
        if (z - 0x96 < arg0->unk28) {
            arg0->unk28 = z - 0x96;
        }
        if (arg0->unkC9 >= 0x39) {
            func_8013DC70(arg0->unk24, z - (0x3C - arg0->unkC9) * 100, arg0->unk2C);
        }
        if (arg0->unkC9 < 20 && !(arg0->unkC9 & 1)) {
            arg0->unkC8 = 0;
        } else {
            arg0->unkC8 = 15;
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 1;
            Obj_Countdown_800558AC(arg0, 0x3C);
            func_80052058(arg0, 0x16);
            func_80052154(arg0, 0x16);
            arg0->unkD4 = 0;
            arg0->unkE0.f.b22 = 0;
        }
        break;
    }
}
