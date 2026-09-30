#include "ctx.h"
#include "player.h"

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
    s16 unk5E;
    char pad60[0x74 - 0x60];
    s32 unk74;
    char pad78[0x7C - 0x78];
    s8 unk7C;
    char pad7D[0x7F - 0x7D];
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
    s16 unkD4;
    s16 unkD6;
    char padD8[0xDE - 0xD8];
    u8 unkDE;
    char padDF[0xE0 - 0xDF];
    union {
        u32 w;
        struct {
            u32 b0 : 1;
            u32 b1 : 11;
            u32 b12 : 1;
            u32 b13 : 1;
            u32 b14 : 1;
            u32 b15 : 1;
            u32 b16 : 8;
            u32 b24 : 2;
            u32 hi : 6;
        } f;
    } unkE0;
} Actor;

typedef struct {
    s16 x, y, z;
} Vec3s;

extern Player D_800EC2A0_player;
extern u32 D_800EC410;
extern u16 D_800AE9D2;
extern u16 D_800AE9D0;

extern s32 func_80057160(Actor *, s32, s32);
extern void func_80051E54(Actor *);
extern void func_8005868C(Actor *, s32);
extern void func_8013FD8C(Actor *);
extern void func_80058154(Actor *, s16);
extern s32 func_80140298(Actor *);
extern void func_8014020C(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_80140670(Actor *);
extern void func_800570F4(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8006B450(s16, s16, s16);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void func_80070BD0(void *, s32, s32, s32);
extern void func_800881F8(s32);
extern s32 func_8013FEE8(Actor *);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern void func_801404A4(Actor *, s32);
extern s32 func_800567D8(Actor *, s32, s32, s32);
extern void func_8013F630(Actor *, s32, s32, s32, s32);
extern s32 func_801404EC(Actor *);
extern void func_80140578(Actor *);
extern void func_8013F550(s32);
extern void func_801400A4(Actor *);

void func_801407DC(Actor *a) {
    Vec3s v;

    if (((a->unkE0.w >> 3) & 1) == 0) {
        a->unk4A = -0x3EFF;
        a->unk81 = 5;
        a->unkE0.f.b12 = 0;
        a->unkE0.f.b24 = 1;
        a->unkE0.f.b15 = 0;
        a->unkE0.f.b0 = 0;
        a->unk44 = 0xFA;
        a->unkE0.f.b0 = 0;
        a->unk46 = 0x1EA;
        a->unk48 = 0;
        a->unkC8 = 0;
        a->unkE0.f.b13 = 1;
        a->unk74 = func_80057160(a, 7, 0xD9);
        func_80051E54(a);
        a->unkDE = 0;
        if (a->unk8C != 0) {
            func_8005868C(a, 1);
        }
        a->unk7F = 2;
        a->unk28 = a->unk9C;
        a->unk9C -= 0x68;
        a->unk5C = a->unk88[2].unk0;
        func_8013FD8C(a);
        a->unkE0.w |= 8;
    }
    func_80058154(a, a->unk44);
    if (func_80140298(a) == 0) {
        func_8014020C(a);
        a->unkCF = 0;
        switch (a->unk80) {
        case 5:
            if (a->unk5C >= a->unk88[a->unk7F].unk2) {
                a->unk80 = 3;
                a->unk7F = 0;
                a->unk5C = a->unk88[0].unk0;
                Obj_Countdown_800558AC(a, 0);
            }
            break;
        case 6:
            a->unk5E = 2;
            a->unk96 += 7;
            a->unk28 += a->unk96;
            a->unkD4 += 5;
            a->unkD6 += 5;
            func_80140670(a);
            func_800570F4(a, a->unk88[a->unk7F].unk2);
            if (a->unk9C + 100 < a->unk28) {
                a->unk28 = a->unk9C + 100;
                a->unk80 = 7;
                Obj_PlaySE_80055424(a, 0x4D);
                func_8006B450(a->unk24, a->unk28, a->unk2C);
            }
            break;
        case 7:
            a->unk5E = 2;
            func_800570F4(a, a->unk88[a->unk7F].unk2);
            if (D_800EC410 % 20 < 5) {
                v.x = a->unk24 + ((((u16)(D_800AE9D2 = D_800AE9D2 * 5 + 1)) >> 8) - 0x80) * 2;
                v.y = a->unk28 - (((u16)(D_800AE9D2 = D_800AE9D2 * 5 + 1)) >> 8) - 0x12C;
                v.z = a->unk2C + ((((u16)(D_800AE9D2 = D_800AE9D2 * 5 + 1)) >> 8) - 0x80) * 2;
                Effect_Spawn_80069918(7, &v);
                func_80070BD0(&a->unk24, 1, 0, 0x100);
                if ((((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) & 0xF) == 0) {
                    Obj_PlaySE_80055424(a, 0x5B);
                }
            }
            break;
        case 2:
            if (!(a->unkE0.w & 1)) {
                a->unkC8 = 0;
                a->unk28 = a->unk9C + 0x68;
                func_80051E54(a);
                a->unkDE = 0;
                func_8013FD8C(a);
                if (a->unk7C != -1) {
                    func_800881F8(a->unk7C);
                }
                a->unk7C = -1;
            } else if (func_8013FEE8(a) != 0) {
                a->unk80 = 3;
                a->unk7F = 0;
                a->unk5C = a->unk88[0].unk0;
                Obj_Countdown_800558AC(a, 0xF);
            }
            break;
        case 3:
            Obj_TurnToward_8005687C(a, D_800EC2A0_player.posX - a->unk24, D_800EC2A0_player.posZ - a->unk2C, 0, a->unkB0);
            func_801404A4(a, 0);
            if (Obj_Countdown_800558AC(a, -1) == 0) {
                if (func_800567D8(a, 0x5A, 0xB50, 0x1200) != 0) {
                    a->unk80 = 4;
                    a->unk7F = 3;
                    a->unk5C = a->unk88[3].unk0;
                }
            }
            break;
        case 4:
            Obj_TurnToward_8005687C(a, D_800EC2A0_player.posX - a->unk24, D_800EC2A0_player.posZ - a->unk2C, 0, a->unkB0);
            if (a->unk5C == a->unk88[a->unk7F].unk0 + 15) {
                func_8013F630(a, 0, 0xC8, 0x1C2, 0);
            }
            func_801404A4(a, 1);
            if (a->unk5C >= a->unk88[a->unk7F].unk2) {
                a->unk80 = 3;
                a->unk7F = 0;
                a->unk5C = a->unk88[0].unk0;
                Obj_Countdown_800558AC(a, func_801404EC(a));
            }
            break;
        }
        func_80140578(a);
    }
    func_8013F550(0);
    func_8013F550(1);
    func_801400A4(a);
}
