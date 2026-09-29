#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Player {
    /* 0x00 */ char pad0[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ u16 unk28;
    /* 0x2A */ u16 unk2A;
    /* 0x2C */ u16 unk2C;
} Player;

typedef struct Actor {
    /* 0x00 */ char pad0[0x24];
    /* 0x24 */ u16 unk24;
    /* 0x26 */ u16 unk26;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ u16 unk2C;
    /* 0x2E */ char pad2E[0x44 - 0x2E];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ char pad4C[0x5C - 0x4C];
    /* 0x5C */ u16 unk5C;
    /* 0x5E */ char pad5E[0x74 - 0x5E];
    /* 0x74 */ s32 unk74;
    /* 0x78 */ s32 unk78;
    /* 0x7C */ char pad7C[3];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ char pad81[0x88 - 0x81];
    /* 0x88 */ Entry *unk88;
    /* 0x8C */ char pad8C[0x8F - 0x8C];
    /* 0x8F */ u8 unk8F;
    /* 0x90 */ char pad90[0x9C - 0x90];
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ char pad9E[0xA0 - 0x9E];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ char padA2[0xA8 - 0xA2];
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ char padAA[0xB0 - 0xAA];
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ char padB2[0xBC - 0xB2];
    /* 0xBC */ s16 unkBC;
    /* 0xBE */ s16 unkBE;
    /* 0xC0 */ s16 unkC0;
    /* 0xC2 */ char padC2[0xCD - 0xC2];
    /* 0xCD */ u8 unkCD;
    /* 0xCE */ char padCE[0xDC - 0xCE];
    /* 0xDC */ u8 unkDC;
    /* 0xDD */ char padDD[0xE0 - 0xDD];
    /* 0xE0 */ struct {
        u32 b0 : 3;
        u32 b3 : 1;
        u32 b4 : 8;
        u32 b12 : 1;
        u32 b13 : 1;
        u32 b14 : 2;
        u32 b16 : 1;
        u32 b17 : 7;
        u32 b24 : 2;
        u32 b26 : 6;
    } unkE0;
} Actor;

extern Player D_800EC2A0_player;

extern void func_80055F3C(Actor *, s32);
extern void func_80058154(Actor *, s16);
extern s32 func_8013DFA8(Actor *);
extern s32 func_80057160(Actor *, s32, s32);
extern void func_80055E8C(Actor *, s32);
extern void func_80055BBC(Actor *, s32);
extern void func_8013DD60(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern s32 func_800567D8(Actor *, s32, s32, s32);
extern void func_8013DD14(Actor *);
extern void func_800570F4(Actor *, s32);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern void func_8013DC3C(Actor *);
extern void func_8013DBBC(Actor *);
extern void func_8013DB34(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013DE44(Actor *);
extern void func_8013DB70(Actor *);
extern void func_8013DD80(Actor *);

void func_8013E02C(Actor *arg0) {
    s16 temp;

    if (arg0->unkE0.b3 == 0) {
        arg0->unkB0 = 0x5B;
        temp = arg0->unk9C - 0xC8;
        arg0->unk9C = temp;
        arg0->unk28 = temp;
        arg0->unkA0 = 0x64;
        arg0->unkE0.b12 = 0;
        arg0->unkE0.b24 = 2;
        arg0->unk44 = 0x3C;
        arg0->unk48 = 0x201;
        arg0->unk4A = -0x7EFD;
        arg0->unk46 = 0x64;
        arg0->unk7F = 0;
        arg0->unkCD = 1;
        arg0->unkDC = 1;
        arg0->unk5C = arg0->unk88->unk0;
        arg0->unkE0.b13 = 1;
        arg0->unk74 = func_80057160(arg0, 0xA, 0x9C);
        arg0->unk78 = func_80057160(arg0, 6, 0x70);
        func_80055F3C(arg0, 8);
        arg0->unkE0.b3 = 1;
    }
    func_80058154(arg0, arg0->unk44);
    if (func_8013DFA8(arg0) != 0) {
        return;
    }
    switch (arg0->unk80) {
    case 1:
        func_80055E8C(arg0, 8);
        func_80055BBC(arg0, 8);
        func_8013DD60(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (func_800567D8(arg0, 0x168, -0x1000, 0x400) != 0) {
                func_8013DD14(arg0);
            }
        }
        break;
    case 2:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C, 0, 0x1000);
        func_8013DC3C(arg0);
        func_8013DBBC(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 3;
            arg0->unkA8 = 0;
            arg0->unkE0.b16 = 1;
            arg0->unkBC = D_800EC2A0_player.unk24;
            arg0->unkC0 = D_800EC2A0_player.unk2C;
            arg0->unkBE = D_800EC2A0_player.unk28 - 0xC8;
            arg0->unk8F = 0;
            func_8013DB34(arg0);
        }
        break;
    case 3:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
        if (arg0->unk8F < 3) {
            arg0->unk8F++;
            if (arg0->unk8F == 3) {
                Obj_PlaySE_80055424(arg0, 0xA6);
            }
        }
        func_8013DE44(arg0);
        func_8013DC3C(arg0);
        func_8013DBBC(arg0);
        func_8013DB70(arg0);
        break;
    case 4:
        func_8013DD80(arg0);
        break;
    }
}
