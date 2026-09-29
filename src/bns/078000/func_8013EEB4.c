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
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    s16 unk5E;
    char pad60[0x74 - 0x60];
    s32 unk74;
    char pad78[0x7C - 0x78];
    s8 unk7C;
    u8 unk7D;
    char pad7E;
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Entry *unk88;
    u16 unk8C;
    char pad8E[0x96 - 0x8E];
    s16 unk96;
    char pad98[0x9C - 0x98];
    s16 unk9C;
    char pad9E[0xB0 - 0x9E];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    char padC9[0xCF - 0xC9];
    u8 unkCF;
    char padD0[0xD4 - 0xD0];
    u16 unkD4;
    u16 unkD6;
    char padD8[0xDE - 0xD8];
    u8 unkDE;
    char padDF;
    u32 unkE0;
} Actor;

extern Player D_800EC2A0_player;
extern u32 D_800EC410;
extern u16 D_800AE9D0;
extern u16 D_800AE9D2;

extern s32 func_80057160(Actor *, s32, s32);
extern void func_80051E54(Actor *);
extern void func_8005868C(Actor *, s32);
extern void func_8013E464(Actor *);
extern void func_80058154(Actor *, s16);
extern s32 func_8013E970(Actor *);
extern void func_8013E8E4(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013ED48(Actor *);
extern void func_800570F4(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8006B450(s16, s16, s16);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void func_80070BD0(void *, s32, s32, s32);
extern void func_800881F8(s32);
extern s32 func_8013E5C0(Actor *);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern void func_8013EB7C(Actor *, s32);
extern s32 func_800567D8(Actor *, s32, s32, s32);
extern void func_8013D4FC(Actor *, s32, s32, s32, s32);
extern s32 func_8013EBC4(Actor *);
extern void func_8013EC50(Actor *);
extern void func_8013D41C(s32);
extern void func_8013E77C(Actor *);

void func_8013EEB4(Actor *arg0) {
    Vec3s sp18;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unk4A = -0x3EFF;
        arg0->unk81 = 5;
        arg0->unk48 = 0;
        arg0->unkE0 &= ~0x1000;
        arg0->unkE0 &= ~0x3000000;
        arg0->unkE0 |= 0x1000000;
        arg0->unkE0 &= ~0x8000;
        arg0->unkE0 &= ~1;
        arg0->unk44 = 0xFA;
        arg0->unkE0 &= ~1;
        arg0->unk46 = 0x1EA;
        arg0->unkC8 = 0;
        arg0->unkE0 |= 0x2000;
        arg0->unk74 = func_80057160(arg0, 7, 0xD9);
        func_80051E54(arg0);
        arg0->unkDE = 0;
        if (arg0->unk8C != 0) {
            func_8005868C(arg0, 1);
        }
        arg0->unk7F = 2;
        arg0->unk28 = arg0->unk9C;
        arg0->unk9C -= 0x68;
        arg0->unk5C = arg0->unk88[2].unk0;
        func_8013E464(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (func_8013E970(arg0) == 0) {
        func_8013E8E4(arg0);
        arg0->unkCF = 0;
        switch (arg0->unk80) {
        case 5:
            if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
                arg0->unk80 = 3;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[0].unk0;
                Obj_Countdown_800558AC(arg0, 0);
            }
            break;
        case 6:
            arg0->unk5E = 2;
            arg0->unk96 += 7;
            arg0->unk28 += arg0->unk96;
            arg0->unkD4 += 5;
            arg0->unkD6 += 5;
            func_8013ED48(arg0);
            func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
            if (arg0->unk9C + 100 < arg0->unk28) {
                arg0->unk28 = arg0->unk9C + 100;
                arg0->unk80 = 7;
                Obj_PlaySE_80055424(arg0, 0x4D);
                func_8006B450(arg0->unk24, arg0->unk28, arg0->unk2C);
            }
            break;
        case 7:
            arg0->unk5E = 2;
            func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
            if (D_800EC410 % 20 < 5) {
                D_800AE9D2 = D_800AE9D2 * 5 + 1;
                sp18.x = arg0->unk24 + (((D_800AE9D2 >> 8) - 0x80) * 2);
                D_800AE9D2 = D_800AE9D2 * 5 + 1;
                sp18.y = arg0->unk28 - (D_800AE9D2 >> 8) - 0x12C;
                D_800AE9D2 = D_800AE9D2 * 5 + 1;
                sp18.z = arg0->unk2C + (((D_800AE9D2 >> 8) - 0x80) * 2);
                Effect_Spawn_80069918(7, &sp18);
                func_80070BD0(&arg0->unk24, 1, 0, 0x100);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                if (((D_800AE9D0 >> 8) & 0xF) == 0) {
                    Obj_PlaySE_80055424(arg0, 0x5B);
                }
            }
            break;
        case 2:
            if (!(arg0->unkE0 & 1)) {
                arg0->unkC8 = 0;
                arg0->unk28 = arg0->unk9C + 0x68;
                func_80051E54(arg0);
                arg0->unkDE = 0;
                func_8013E464(arg0);
                if (arg0->unk7C != -1) {
                    func_800881F8(arg0->unk7C);
                }
                arg0->unk7C = -1;
            } else if (func_8013E5C0(arg0) != 0) {
                arg0->unk80 = 3;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[0].unk0;
                Obj_Countdown_800558AC(arg0, 0xF);
            }
            break;
        case 3:
            Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C, 0, arg0->unkB0);
            func_8013EB7C(arg0, 0);
            if (Obj_Countdown_800558AC(arg0, -1) == 0 && func_800567D8(arg0, 0x5A, 0xB50, 0x1200) != 0) {
                arg0->unk80 = 4;
                arg0->unk7F = 3;
                arg0->unk5C = arg0->unk88[3].unk0;
            }
            break;
        case 4:
            Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C, 0, arg0->unkB0);
            if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 0xF) {
                func_8013D4FC(arg0, 0, 0xC8, 0x1C2, 0);
            }
            func_8013EB7C(arg0, 1);
            if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
                arg0->unk80 = 3;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[0].unk0;
                Obj_Countdown_800558AC(arg0, func_8013EBC4(arg0));
            }
            break;
        }
        func_8013EC50(arg0);
    }
    func_8013D41C(0);
    func_8013D41C(1);
    func_8013E77C(arg0);
}
