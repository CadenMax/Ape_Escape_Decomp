#include "ctx.h"
#define ABS(x) ((x) < 0 ? -(x) : (x))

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
    char pad5E[0x7C - 0x5E];
    u8 unk7C;
    char pad7D[0x7F - 0x7D];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0x96 - 0x8C];
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    char padA2[0xA6 - 0xA2];
    s16 unkA6;
    char padA8[0xAA - 0xA8];
    s16 unkAA;
    char padAC[0xB0 - 0xAC];
    s16 unkB0;
    char padB2[0xB4 - 0xB2];
    s32 unkB4;
    char padB8[0xC8 - 0xB8];
    u8 unkC8;
    char padC9[0xDC - 0xC9];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Actor;

typedef struct {
    char pad0[0x28];
    s32 unk28;
} Player;

extern Player D_800EC2A0_player;
extern s32 D_800EC2C8;
extern u16 D_800AE9D2;

extern u8 func_8008850C(s32, s32, void *);
extern void func_80055F3C(Actor *, s32);
extern void func_80058154(Actor *, s16);
extern void func_80055E8C(Actor *, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern s32 func_800567D8(Actor *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_80055C20(Actor *, s32);
extern s32 func_8002FB70(s32);
extern s32 func_8005830C(Actor *, s32);
extern void func_8013E620(Actor *);
extern s32 func_80058240(Actor *, s32, s16, s16, s16, s32, s32);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern void func_80056220(Actor *, s32);
extern s32 func_80056E9C(s32, s32, s32);
extern s32 Math_AngleXZ_80046360(s32, s32);
extern void func_8013E670(Actor *);

void func_8013E6BC(Actor *a) {

    if (((a->unkE0 >> 3) & 1) == 0) {
        a->unkA0 = 0x32;
        a->unkB0 = 0x7D;
        a->unk48 = 1;
        a->unk4A = -0x7EFD;
        a->unkC8 = 4;
        a->unk46 = 0x64;
        a->unkAA = 0;
        a->unkDC = 0;
        a->unkE0 &= ~0x1000;
        a->unk7C = func_8008850C(0x70BA, 0x600, &a->unk24);
        func_80055F3C(a, 0x32);
        a->unk7F = 0;
        a->unk5C = a->unk88[0].unk0;
        a->unkE0 |= 8;
    }
    func_80058154(a, a->unk44);
    switch (a->unk80) {
    case 1:
        func_80055E8C(a, 0x32);
        a->unk96 = 0;
        Obj_ApplyVelocity_80055510(a);
        if (a->unk9C < D_800EC2A0_player.unk28 && D_800EC2A0_player.unk28 - a->unk9C < 0x800) {
            if (func_80056C78(a, 0, 0, 0) >= D_800EC2A0_player.unk28) {
                if (func_800567D8(a, 0x168, -0x1000, 0x400) != 0) {
                    a->unk80 = 2;
                    a->unkB0 = 0x71;
                    D_800AE9D2 = D_800AE9D2 * 5 + 1;
                    Obj_Countdown_800558AC(a, ((u32)(((D_800AE9D2 & 0xFFFF) >> 8) * 5) >> 6) + 0x28);
                }
            }
        }
        break;
    case 2: {
        s32 d;
        func_80055C20(a, 0x12);
        a->unkAA = (a->unkAA + 0xAA) % 0x1000;
        {
            s32 t = a->unk28 + 0x100;
            d = (D_800EC2C8 - t) >> 3;
        }
        if (ABS(d) > 0x32) {
            d = (d > 0) ? 0x32 : -0x32;
        }
        a->unk96 = d + ((func_8002FB70(a->unkAA) * 30) >> 12);
        Obj_ApplyVelocity_80055510(a);
        if (func_8005830C(a, 0) == 6) {
            func_8013E620(a);
            return;
        }
        a->unkB4 = func_80058240(a, 0x32, a->unk24, a->unk28, a->unk2C, a->unk48, a->unk4A);
        if (func_80056C78(a, 0, 0, 0) < a->unk28) {
            a->unk80 = 3;
        }
        if (Obj_Countdown_800558AC(a, -1) == 0) {
            a->unk80 = 3;
        }
        break;
    }
    case 3: {
        s32 d;
        Obj_TurnToward_8005687C(a, a->unk9A - a->unk24, a->unk9E - a->unk2C, 0, a->unkB0);
        func_80056220(a, 0x12);
        a->unkAA = (a->unkAA + 0xAA) % 0x1000;
        d = (a->unk9C - a->unk28) >> 2;
        if (ABS(d) > 0x14) {
            d = (d > 0) ? 0x14 : -0x14;
        }
        a->unk96 = d + ((func_8002FB70(a->unkAA) * 30) >> 12);
        Obj_ApplyVelocity_80055510(a);
        if (func_80056E9C(a->unk9A - a->unk24, a->unk9E - a->unk2C, a->unkA6) != 0) {
            if (ABS(a->unk9C - a->unk28) < 0x14) {
                a->unkAA = (Math_AngleXZ_80046360(a->unk24 - a->unk9A, a->unk2C - a->unk9E) + 0x1400) % 0x1000;
                a->unk80 = 1;
                a->unk96 = 0;
                a->unkB0 = 0x7D;
                a->unk28 = a->unk9C;
            }
        }
        break;
    }
    }
    func_8013E670(a);
}
