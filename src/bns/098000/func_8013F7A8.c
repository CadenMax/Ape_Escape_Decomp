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
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char pad30[0x44 - 0x30];
    s16 unk44;
    char pad46[0x5C - 0x46];
    u16 unk5C;
    char pad5E[0x60 - 0x5E];
    s16 unk60;
    char pad62[0x64 - 0x62];
    s16 unk64;
    char pad66[0x7F - 0x66];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Entry *unk88;
    char pad8C[0x94 - 0x8C];
    s16 unk94;
    char pad96[0x98 - 0x96];
    s16 unk98;
    char pad9A[0xAE - 0x9A];
    s16 unkAE;
    char padB0[0xC9 - 0xB0];
    u8 unkC9;
    char padCA[0xE0 - 0xCA];
    u32 unkE0;
} Actor;

extern s32 D_800EC2C8;
extern Player D_800EC2A0_player;
extern u16 D_800AE9D0;
extern s32 D_80140D50;
extern s32 D_80140D40;
extern u8 D_800B1DB0[];

extern void func_8013F528(Actor *);
extern void func_80058154(Actor *, s16);
extern void func_8013F37C(Actor *);
extern void func_8013F6FC(Actor *);
extern s32 Player_WithinXZ_80057114(s32, s32, s32);
extern void func_8013F64C(Actor *);
extern void func_8013F5F8(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);
extern void func_8013F450(Actor *);
extern void func_8005698C(Actor *);
extern void func_80056220(Actor *, s32);
extern s32 func_80055390(Actor *, s32);
extern void func_800553EC(Actor *, s32);
extern void func_80052058(Actor *, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013F490(Actor *);
extern void Sound_PlaySE_800878D0(s32);
extern void Effect_Spawn_80069918(s32, Vec3s *);
extern void func_800702E4(Vec3s *, void *, s32, s32, void *);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern void func_8013F4D4(Actor *, s32);
extern void func_8013E7A0();
extern void func_80051EB8(Actor *, s32);

#define RAND8() (t = D_800AE9D0 * 5 + 1, D_800AE9D0 = t, t >> 8)
#define RAND9() (t = D_800AE9D0 * 5 + 1, D_800AE9D0 = t, t >> 9)

void func_8013F7A8(Actor *arg0) {
    Vec3s v;
    s32 i;
    u16 t;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013F528(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    func_8013F37C(arg0);
    switch (arg0->unk80) {
    case 1:
        func_8013F6FC(arg0);
        if (((D_800EC2C8 - arg0->unk28) < 0 ? -(D_800EC2C8 - arg0->unk28) : (D_800EC2C8 - arg0->unk28)) < 30 &&
            Player_WithinXZ_80057114(arg0->unk24, arg0->unk2C, 0x600) == 0) {
            func_8013F5F8(arg0);
        } else {
            func_8013F64C(arg0);
        }
        break;
    case 2:
        func_8013F6FC(arg0);
        func_8013F64C(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_8013F5F8(arg0);
        }
        break;
    case 3:
        Obj_TurnToward_8005687C(arg0, D_800EC2A0_player.unk24 - arg0->unk24, D_800EC2A0_player.unk2C - arg0->unk2C, 0, 0x1000);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            if (arg0->unk81 != 0) {
                arg0->unk80 = 4;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                Obj_Countdown_800558AC(arg0, 0x1E);
                func_8013F450(arg0);
            } else {
                arg0->unk80 = 6;
                arg0->unk7F = 5;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            }
        }
        break;
    case 4:
        if (arg0->unkC9 != 0) {
            arg0->unkC9--;
            func_8005698C(arg0);
        }
        func_80056220(arg0, 0x2D);
        if (func_80055390(arg0, 0) != 0) {
            arg0->unk80 = 5;
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[2].unk0;
            arg0->unk94 /= -2;
            arg0->unk98 /= -2;
            arg0->unkAE = 0;
            func_800553EC(arg0, 1);
            func_80052058(arg0, 0x39);
            Obj_PlaySE_80055424(arg0, 0xB2);
            func_8013F490(arg0);
            D_80140D50 = 1;
            Sound_PlaySE_800878D0(0x79);
            for (i = 0; i < 32; i++) {
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.x = arg0->unk24 + (((D_800AE9D0 >> 8) - 0x80) * 2);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.y = arg0->unk28 - (D_800AE9D0 >> 8);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.z = arg0->unk2C + (((D_800AE9D0 >> 8) - 0x80) * 2);
                Effect_Spawn_80069918(6, &v);
            }
            v.x = arg0->unk24 + arg0->unk60 / 16;
            v.y = arg0->unk28 - 0x100;
            v.z = arg0->unk2C + arg0->unk64 / 16;
            func_800702E4(&v, D_800B1DB0, 1, 0, &arg0->unk60);
        } else {
            if (arg0->unk7F == 1) {
                func_8013F450(arg0);
            }
            Obj_ApplyVelocity_80055510(arg0);
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2 && arg0->unk7F == 0) {
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            func_8013F4D4(arg0, 0x7C);
        }
        break;
    case 5:
        Obj_ApplyVelocity_80055510(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 2;
            arg0->unk7F = 3;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            Obj_Countdown_800558AC(arg0, 0x3C);
            D_80140D40 = 1;
            func_8013F4D4(arg0, 0xB1);
        }
        break;
    case 6:
        if (arg0->unk5C == arg0->unk88[arg0->unk7F].unk2 - 10) {
            func_800553EC(arg0, 2);
            for (i = 0; i < 24; i++) {
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.x = arg0->unk24 + (((D_800AE9D0 >> 8) - 0x80) * 4);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.y = arg0->unk28 - (D_800AE9D0 >> 9);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.z = arg0->unk2C + (((D_800AE9D0 >> 8) - 0x80) * 4);
                Effect_Spawn_80069918(0x16, &v);
                Effect_Spawn_80069918(6, &v);
            }
            v.x = arg0->unk24;
            v.y = arg0->unk28 - 0x20;
            v.z = arg0->unk2C;
            func_800702E4(&v, D_800B1DB0, 1, 0, 0);
            Sound_PlaySE_800878D0(0x79);
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013E7A0();
            func_80051EB8(arg0, 0);
        }
        break;
    }
}
