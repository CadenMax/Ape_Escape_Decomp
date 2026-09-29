#include "ctx.h"

typedef struct Anim {
    u16 unk0;
    u16 unk2;
    u16 unk4;
} Anim;

typedef struct Actor {
    u8 pad0[0x1C];
    s16 unk1C;
    s16 unk1E;
    s16 unk20;
    s16 unk22;
    s32 unk24;
    s32 unk28;
    u8 pad2C[0x18];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x10];
    u16 unk5C;
    s16 unk5E;
    s16 unk60;
    s16 unk62;
    s16 unk64;
    u8 pad66[0x16];
    s8 unk7C;
    s8 unk7D;
    s8 unk7E;
    u8 unk7F;
    u8 unk80;
    u8 pad81[7];
    Anim *unk88;
    u8 unk8C;
    u8 unk8D;
    u8 unk8E;
    u8 unk8F;
    u8 pad90[4];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 pad9A[6];
    s16 unkA0;
    u8 padA2[8];
    s16 unkAA;
    s16 unkAC;
    s16 unkAE;
    u8 padB0[0x18];
    u8 unkC8;
    u8 padC9[0x14];
    u8 unkDD;
    u8 padDE[2];
    u32 unkE0;
} Actor;

extern u16 D_800AE9D0;

extern void func_80058658(Actor *, s32);
extern void func_8005868C(Actor *, s32);
extern void func_8013DA9C(Actor *);
extern void func_80058154(Actor *, s32);
extern void func_80057524(Actor *, s32, s32, s32, s32);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_800553EC(Actor *, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern s16 func_80056C78(Actor *, s32, s32, s32);
extern s32 func_8008850C(s32, s32, void *);
extern void func_80058240(Actor *, s32, s32, s32, s32, s32, s32);
extern void func_800585F0(Actor *, s32, s32, s32);
extern s16 func_8005848C(Actor *, void *, s32, s32);
extern void func_8013E11C(Actor *);
extern void func_8013E02C(Actor *, s32, s32, s32);
extern s32 func_8005830C(Actor *, s32);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013E19C(Actor *);

void func_8013E200(Actor *arg0) {
    s16 temp_v0;
    s32 var_s3;
    s32 var_v0;
    s32 temp_s0;
    s32 temp_s2;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkA0 = 0x12C;
        arg0->unk8F = 0;
        arg0->unk44 = 1;
        arg0->unk46 = 0x320;
        arg0->unk48 = 1;
        arg0->unk4A = -0x7EFD;
        arg0->unk8E = 1;
        arg0->unkE0 = arg0->unkE0 & ~0x40;
        func_80058658(arg0, 0);
        func_8005868C(arg0, 1);
        arg0->unkC8 = 8;
        arg0->unk96 = 0;
        arg0->unk8F = 0;
        arg0->unkAA = 0;
        arg0->unkAE = 0;
        arg0->unk28 -= 0x7D0;
        arg0->unk94 = (arg0->unk60 * 0x31) >> 12;
        arg0->unk98 = (arg0->unk64 * 0x31) >> 12;
        D_800AE9D0 = (D_800AE9D0 * 5) + 1;
        arg0->unkDD = (D_800AE9D0 >> 8) & 1;
        arg0->unk7C = -1;
        func_8013DA9C(arg0);
        arg0->unk7F = 1;
        arg0->unk5C = arg0->unk88->unk4;
        arg0->unkE0 = arg0->unkE0 | 8;
    }
    func_80058154(arg0, arg0->unk44);
    var_v0 = (arg0->unk28 - arg0->unk1E) * 100;
    if (var_v0 < 0) {
        var_v0 += 0x3FF;
    }
    arg0->unkA0 = 0x12C - (var_v0 >> 10);
    if ((arg0->unkDD == 0) && (arg0->unk5C == 0)) {
        func_80057524(arg0, 6, 0, 0, 0);
        Obj_PlaySE_80055424(arg0, 0xAF);
        func_800553EC(arg0, 0);
    }
    temp_s0 = arg0->unk80;
    switch (temp_s0) {
    case 1:
        var_s3 = 0;
        arg0->unk96 = arg0->unk96 + 7;
        Obj_ApplyVelocity_80055510(arg0);
        temp_v0 = func_80056C78(arg0, 0, 0, 0);
        if (temp_v0 < arg0->unk28) {
            arg0->unk28 = temp_v0;
            temp_s2 = arg0->unkDD;
            arg0->unk8F = arg0->unk8F + 1;
            switch (temp_s2) {
            case 0:
                arg0->unk98 = 0;
                arg0->unk96 = 0;
                arg0->unk94 = 0;
                arg0->unk80 = 2;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88->unk0;
                break;
            case 1:
                func_80057524(arg0, 6, 0, 0, 0);
                Obj_PlaySE_80055424(arg0, 0xAF);
                func_800553EC(arg0, 0);
                if (arg0->unk8F == 5) {
                    arg0->unk98 = 0;
                    arg0->unk96 = 0;
                    arg0->unk94 = 0;
                    arg0->unk80 = 2;
                    arg0->unk7F = temp_s2;
                    arg0->unk5C = arg0->unk88->unk4;
                    arg0->unk7C = func_8008850C(0x707C, 0x1000, &arg0->unk24);
                } else {
                    arg0->unk96 = -arg0->unk96 / 2;
                }
                var_s3 = 0xA00;
                break;
            }
        }
        func_80058240(arg0, 0xC8, arg0->unk1C, arg0->unk1E, arg0->unk20, var_s3 | 1, 0x201);
        break;
    case 2:
        func_800585F0(arg0, 0x31, 0, 1);
        if (func_8005848C(arg0, &arg0->unk24, 0xC8, (u8)(arg0->unk8C - 1)) != 0) {
            func_8013E11C(arg0);
        } else {
            if (arg0->unkDD == 0) {
                func_8013E02C(arg0, 0x10, 0xC8, 0);
            }
            Obj_ApplyVelocity_80055510(arg0);
        }
        if (func_8005830C(arg0, 0) == 6) {
            Obj_Countdown_800558AC(arg0, 0xA);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_8013E19C(arg0);
        }
        break;
    }
}
