#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x44 - 0x2C];
    s16 unk44;
    char pad46[0x5C - 0x46];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    char pad82[0x88 - 0x82];
    Entry *unk88;
    char pad8C[0x9A - 0x8C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[0xA4 - 0xA0];
    s16 unkA4;
    s16 unkA6;
    char padA8[0xB0 - 0xA8];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    u8 unkC9;
    char padCA[0xE0 - 0xCA];
    u32 unkE0;
} Actor;

extern s32 D_800EC2C8;
extern s32 D_80140CF4;
extern s32 D_80140D40;

extern void func_8013ED4C(Actor *);
extern void func_8013D910();
extern void func_80058154(Actor *, s16);
extern s32 func_8013EC70(Actor *);
extern void func_8013E8CC(Actor *);
extern void func_8013EAD4(Actor *);
extern void func_800570F4(Actor *, s32);
extern s32 func_8005656C(Actor *, s16, s32, s16, s16);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8013E7F0(Actor *);
extern void func_80055C20(Actor *, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern s32 func_80055390(Actor *, s32);
extern s32 func_80055AC0(Actor *, s16, s16, s32);
extern void func_8005698C(Actor *);
extern void func_8013E7C8(Actor *);
extern void func_8013E814(Actor *);
extern void func_8013E650(Actor *, s32);
extern void func_80055A08(Actor *, s32);
extern void func_8013EBC0(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013EC24(Actor *);
extern void func_8013E4E0(Actor *);

void func_8013EE4C(Actor *arg0) {
    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013ED4C(arg0);
        arg0->unkA6 = 0x600;
        func_8013D910();
        D_80140CF4 = 3;
        arg0->unk80 = 8;
        arg0->unk7F = 12;
        arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (func_8013EC70(arg0) != 0) {
        return;
    }
    func_8013E8CC(arg0);
    func_8013EAD4(arg0);
    if (((D_800EC2C8 - arg0->unk28) < 0 ? -(D_800EC2C8 - arg0->unk28) : (D_800EC2C8 - arg0->unk28)) < 0x600) {
        arg0->unkC8 = 15;
    } else {
        arg0->unkC8 = 0;
    }
    switch (arg0->unk80) {
    case 8:
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk0 + 1);
        if (func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA4) == 0) {
            arg0->unk80 = 9;
            Obj_PlaySE_80055424(arg0, 0xAC);
        }
        break;
    case 9:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            switch (arg0->unk7F) {
            case 3:
                func_8013E7F0(arg0);
                break;
            case 12:
                arg0->unk7F = 13;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                break;
            case 13:
                arg0->unk7F = 2;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                break;
            case 2:
                arg0->unk7F = 3;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                break;
            }
        }
        break;
    case 6:
        func_80055C20(arg0, 0xC);
        Obj_ApplyVelocity_80055510(arg0);
        if (func_80055390(arg0, 0) != 0) {
            arg0->unk80 = 7;
            arg0->unkB0 = 0x38;
        }
        break;
    case 7:
        if (arg0->unkC9 != 0) {
            arg0->unkC9--;
        }
        if (func_80055AC0(arg0, arg0->unk9A, arg0->unk9E, 0x14) != 0 && arg0->unkC9 == 0) {
            if (arg0->unk81 >= 13) {
                func_8013E7F0(arg0);
            } else {
                func_8013E7C8(arg0);
            }
        } else {
            Obj_ApplyVelocity_80055510(arg0);
        }
        break;
    case 1:
        func_8005698C(arg0);
        if (arg0->unk7F == 3 && arg0->unk5C == arg0->unk88[arg0->unk7F].unk0 + 0x29) {
            func_8013E7C8(arg0);
        }
        break;
    case 2:
        func_8005698C(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013E814(arg0);
        }
        break;
    case 3:
        if (arg0->unk88[arg0->unk7F].unk2 - arg0->unk5C <= D_80140CF4 * 5 - 1) {
            func_8013E650(arg0, arg0->unk88[arg0->unk7F].unk2 - arg0->unk5C);
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 4;
            arg0->unk7F = 6;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 4:
        func_80055A08(arg0, 0x1C);
        func_8005698C(arg0);
        func_8013EBC0(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 5;
            arg0->unk7F = 7;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            Obj_Countdown_800558AC(arg0, D_80140CF4 * 51);
            D_80140D40 = 1;
        }
        break;
    case 5:
        func_80055A08(arg0, 0x1C);
        func_8013EBC0(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0 && arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            switch (arg0->unk7F) {
            case 7:
                arg0->unk7F = 8;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                break;
            case 8:
                arg0->unk7F = 10;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                break;
            case 10:
                func_8013E814(arg0);
                break;
            }
        }
        break;
    }
    func_8013EC24(arg0);
    func_8013E4E0(arg0);
}
