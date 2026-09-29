#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Point {
    u16 x;
    u16 y;
    u16 z;
    u16 pad;
} Point;

typedef struct Player {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
} Player;

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    s32 unk28;
    u16 unk2C;
    char pad2E[0x44 - 0x2E];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x50 - 0x4C];
    u32 unk50;
    char pad54[0x5C - 0x54];
    u16 unk5C;
    char pad5E[2];
    s16 unk60;
    char pad62[2];
    s16 unk64;
    char pad66[0x7C - 0x66];
    s8 unk7C;
    u8 unk7D;
    char pad7E;
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[2];
    u8 unk8E;
    u8 unk8F;
    Point *unk90;
    char pad94[0x9C - 0x94];
    s16 unk9C;
    char pad9E[2];
    s16 unkA0;
    char padA2[0xA8 - 0xA2];
    s16 unkA8;
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
    s16 unkB2;
    char padB4[0xC8 - 0xB4];
    u8 unkC8;
    u8 unkC9;
    char padCA[0xDC - 0xCA];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Actor;

extern Player D_800EC2A0_player;

extern void func_80058658(Actor *, s32);
extern void func_80058154(Actor *, s16);
extern s32 func_800585F0(Actor *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern s32 func_80140FD4(Actor *);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern s32 func_8002FB70(s32);
extern s16 func_8002FC40(s32);
extern void func_8014102C(Actor *, s32);
extern s32 func_801412BC(Actor *);
extern void func_80141214(Actor *);
extern void func_80141290(Actor *);
extern void func_8014124C(Actor *);

void func_801412FC(Actor *arg0) {
    Point *p;
    s16 d;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkA0 = 0x64;
        arg0->unkB0 = 0x5B;
        arg0->unk44 = 0x96;
        arg0->unkC8 = 0xA;
        arg0->unk7D = 0xA;
        arg0->unk48 = 0x201;
        arg0->unk4A = -0x7DFD;
        arg0->unkDC = 3;
        arg0->unk7C = -1;
        arg0->unk46 = 0;
        arg0->unkA8 = 0;
        arg0->unk8E = 0;
        arg0->unkE0 &= ~0x1000;
        arg0->unkE0 &= ~0x3000000;
        arg0->unkE0 |= 0x2000000;
        func_80058658(arg0, 0);
        arg0->unk7F = 0;
        arg0->unk28 = arg0->unk9C - 0x1A4;
        arg0->unk5C = arg0->unk88[0].unk0;
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    switch (arg0->unk80) {
    case 1:
        if (arg0->unkC9 != 0) {
            arg0->unkC9--;
        }
        if (func_800585F0(arg0, 0x28, 1, 0) != 0 && arg0->unkC9 == 0) {
            goto start;
        }
        if (arg0->unkAE == 0) {
            goto idle;
        }
        break;
    case 2:
        if (func_80140FD4(arg0) == 0 && Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 4;
            Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C, 0, arg0->unkB0);
        }
        break;
    case 4:
        if (arg0->unkAE == 0) {
            arg0->unk80 = 5;
            arg0->unkAA = 0;
            arg0->unkB2 = arg0->unkAC;
        }
        func_80140FD4(arg0);
        break;
    case 5:
        arg0->unkAA += 0x5B;
        if (arg0->unkAA > 0x1000) {
            arg0->unkAA = arg0->unkAA % 0x1000;
            arg0->unk80 = 6;
            p = &arg0->unk90[arg0->unk8E];
            Obj_TurnToward_8005687C(arg0, p->x - arg0->unk24, p->z - arg0->unk2C, 0, arg0->unkB0);
        } else {
            d = (((func_8002FB70(arg0->unkAA) << 10) >> 12) + 0x1000) % 0x1000;
            arg0->unkAC = (arg0->unkB2 + d + 0x1000) % 0x1000;
            arg0->unk60 = func_8002FC40(arg0->unkAC);
            arg0->unk64 = func_8002FB70(arg0->unkAC);
            func_80140FD4(arg0);
        }
        break;
    case 6:
        if (arg0->unkAE == 0) {
            arg0->unk80 = 1;
        }
        func_80140FD4(arg0);
        break;
    case 3:
        arg0->unk8F ^= 1;
        func_8014102C(arg0, arg0->unk8F);
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C, 0, 0xB6);
        if (func_801412BC(arg0) == 0 && Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 7;
            func_80141214(arg0);
            func_80141290(arg0);
        }
        break;
    case 7:
        if ((arg0->unk50 >> 28) == 6) {
            arg0->unk80 = 1;
            Obj_Countdown_800558AC(arg0, 0x2D);
        } else if (func_800585F0(arg0, 0x28, 1, 0) != 0) {
        start:
            arg0->unk80 = 2;
            Obj_Countdown_800558AC(arg0, 0x28);
            arg0->unkAE = 0;
        } else {
        idle:
            Obj_ApplyVelocity_80055510(arg0);
        }
        break;
    }
    func_8014124C(arg0);
}
