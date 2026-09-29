#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    char pad0[0x24];
    s32 x;
    s32 y;
    s32 z;
    char pad30[0x44 - 0x30];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    char pad80[0x88 - 0x80];
    Entry *unk88;
    char pad8C[0x94 - 0x8C];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    char pad9A[2];
    s16 unk9C;
    char pad9E[2];
    s16 unkA0;
    char padA2[4];
    s16 unkA6;
    char padA8[0xB0 - 0xA8];
    s16 unkB0;
    char padB2[0xC9 - 0xB2];
    u8 unkC9;
    char padCA[0xE0 - 0xCA];
    u32 unkE0;
} Actor;

extern u16 D_800AE9D0, D_800AE9D2;
extern u8 D_8013F7E8[];
extern u8 D_8013F6A0[];
extern u8 D_800B1FFC[];

extern void func_80056D00(Actor *, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern s32 func_80058240(Actor *, s32, s16, s16, s16, s32, s32);
extern void Effect_SpawnFrom_8006974C(s32, SVECTOR *, void *, s32);
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern void func_800702E4(SVECTOR *, void *, s32, s32, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013E9EC(Actor *, s32);

void func_8013EA38(Actor *arg0) {
    SVECTOR v;
    s32 t;
    s32 i;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkA0 = 0x32;
        arg0->unkB0 = 0x5B;
        arg0->unk48 = 0x201;
        arg0->unk4A = -0x7DFE;
        arg0->unk46 = 1;
        arg0->unk44 = 1;
        func_80056D00(arg0, 100);
        arg0->unk96 = -0x78 - (s32)((((D_800AE9D2 = D_800AE9D2 * 5 + 1) >> 8) * 5U) >> 5);
        arg0->y += 100;
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[0].unk0;
        arg0->unkE0 |= 8;
    }
    arg0->unk96 += 4;
    Obj_ApplyVelocity_80055510(arg0);
    if (((arg0->unkE0 >> 2) & 1) == 0) {
        v.vx = arg0->x;
        v.vy = arg0->y;
        v.vz = arg0->z;
        func_80058240(arg0, 100, arg0->x, arg0->y, arg0->z, arg0->unk48, arg0->unk4A);
        Effect_SpawnFrom_8006974C(0xC8, &v, D_8013F7E8, 0);
        Effect_SpawnFrom_8006974C(0xC8, &v, D_8013F7E8, 0);
        if ((((D_800AE9D0 = D_800AE9D0 * 5 + 1) >> 8) & 7) == 0) {
            Effect_SpawnFrom_8006974C(0xC9, &v, D_8013F7E8, 0);
        }
    }
    if (arg0->unkC9 == 0) {
        if ((t = func_80056C78(arg0, 0, 0, 0)) < arg0->y) {
            v.vx = arg0->x;
            v.vy = t;
            v.vz = arg0->z;
            func_800702E4(&v, D_8013F6A0, 1, 0, 0);
            func_800702E4(&v, D_800B1FFC, 1, 0, 0);
            for (i = 0; i < 16; i++) {
                Effect_SpawnFrom_8006974C(0xCA, &v, D_8013F7E8, 0);
            }
            func_80056D00(arg0, arg0->unkA6);
            arg0->unk98 = 0;
            arg0->unk94 = 0;
            arg0->y = arg0->unk9C;
            arg0->unk96 = -0x78 - (s32)((((D_800AE9D2 = D_800AE9D2 * 5 + 1) >> 8) * 5U) >> 5);
            Obj_Countdown_800558AC(arg0, 0x1E);
            func_8013E9EC(arg0, 0x94);
            func_8013E9EC(arg0, 0x43);
        }
    } else {
        arg0->unkC9--;
    }
}
