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
    /* 0x5E */ char pad5E[0x7F - 0x5E];
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81;
    /* 0x82 */ u8 unk82;
    /* 0x83 */ char pad83[0x88 - 0x83];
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
    /* 0xC2 */ char padC2[0xC9 - 0xC2];
    /* 0xC9 */ u8 unkC9;
    /* 0xCA */ char padCA[0xCD - 0xCA];
    /* 0xCD */ u8 unkCD;
    /* 0xCE */ char padCE[0xDC - 0xCE];
    /* 0xDC */ u8 unkDC;
    /* 0xDD */ char padDD[0xE0 - 0xDD];
    /* 0xE0 */ u32 unkE0;
} Actor;

extern Player D_800EC2A0_player;

extern void func_80055F3C(Actor *, s32);
extern void func_80058154(Actor *, s16);
extern void func_8013F26C(Actor *);
extern void func_80055E8C(Actor *, s32);
extern void func_80055BBC(Actor *, s32);
extern void func_80056400(Actor *, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern s32 func_800567D8(Actor *, s32, s32, s32);
extern void func_8013EFF8(Actor *);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern void func_8013F21C(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013F0F8(Actor *);
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern void func_8013EF6C(Actor *);
extern void func_8013F030(Actor *);
extern void func_80054240(Actor *);

void func_8013F2E0(Actor *arg0) {
    s16 temp;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x5B;
        arg0->unk44 = 0x3C;
        arg0->unk48 = 0x201;
        arg0->unk4A = -0x7EFD;
        arg0->unk46 = 0x64;
        arg0->unkCD = 1;
        arg0->unk81 = 6;
        arg0->unkDC = 8;
        temp = arg0->unk9C - 0xC8;
        arg0->unk9C = temp;
        arg0->unk28 = temp;
        arg0->unk7F = 0;
        arg0->unkE0 |= 0x200000;
        arg0->unk5C = arg0->unk88->unk0;
        func_80055F3C(arg0, 8);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unk82 != 0) {
        arg0->unkE0 &= ~0xC00000;
        func_8013F26C(arg0);
        return;
    }
    switch (arg0->unk80) {
    case 1:
        func_80055E8C(arg0, 8);
        func_80055BBC(arg0, 8);
        func_80056400(arg0, 0x14);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            if (func_800567D8(arg0, 0x168, -0x1000, 0x400) != 0) {
                func_8013EFF8(arg0);
            }
        }
        break;
    case 2:
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C, 0, 0x1000);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2 - 0xA) {
            func_8013F21C(arg0);
        }
        break;
    case 3:
        if (arg0->unk8F < 3) {
            arg0->unk8F++;
            if (arg0->unk8F == 3) {
                Obj_PlaySE_80055424(arg0, 0xA6);
            }
        }
        func_8013F0F8(arg0);
        if (func_80056C78(arg0, 0, 0, 0) < arg0->unk28) {
            func_8013EF6C(arg0);
        } else if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            if (arg0->unk7F != 4) {
                arg0->unk7F = 4;
                arg0->unk5C = arg0->unk88[4].unk0;
            }
        }
        break;
    case 4:
        func_8013F030(arg0);
        break;
    case 5:
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C, 0, 0x1000);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            if (++arg0->unk8F == 3) {
                if (func_800567D8(arg0, 0x168, -0x1000, 0x400) != 0) {
                    func_8013EFF8(arg0);
                } else {
                    arg0->unk80 = 1;
                    arg0->unkC9 = 0;
                }
            }
        }
        break;
    }
    func_80054240(arg0);
}
