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

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Sub {
    char pad0[0xA4];
    s16 unkA4;
} Sub;

typedef struct GameState {
    u32 unk0;
    u8 pad4[0x812E - 4];
    u16 unk812E;
    u8 pad8130[0x8228 - 0x8130];
    Sub *unk8228;
} GameState;

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u16 unk2C;
    char pad2E[0x44 - 0x2E];
    s16 unk44;
    char pad46[0x5C - 0x46];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 unk82;
    char pad83[0x88 - 0x83];
    Entry *unk88;
    char pad8C[0x8E - 0x8C];
    u8 unk8E;
    char pad8F;
    Point *unk90;
    char pad94[0xAE - 0x94];
    s16 unkAE;
    s16 unkB0;
    char padB2[0xB4 - 0xB2];
    s32 unkB4;
    char padB8[0xCB - 0xB8];
    s8 unkCB;
    char padCC[0xE0 - 0xCC];
    u32 unkE0;
} Actor;

extern GameState D_800EC410;
extern u16 D_800AE9D0;

extern void func_8013E930(Actor *);
extern void func_80058154(Actor *, s16);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80051EB8(Actor *, s32);
extern s32 func_8013E888(Actor *);
extern void func_8013E654(Actor *, s32, s32);
extern s16 func_8013E308(Actor *);
extern s32 func_800585F0(Actor *, s32, s32, s32);
extern void Obj_ApplyVelocity_80055510(Actor *);
extern void func_8013E814(Actor *);
extern void func_8013E1F4(Actor *, s32);
extern void func_8013E6A4(Actor *);
extern void func_8013E7A8(Actor *);
extern s32 func_8005830C(Actor *, s32);
extern s32 func_80058240(Actor *, s32, s16, s16, s16, s32, s32);
extern void func_80051DEC(Actor *);
extern void func_8013E4C4(Actor *, s32);
extern void func_8013D54C(s32, s32, Vec3s *, Vec3s *, s32);
extern void func_8013E17C(Actor *);
extern void func_8013DF2C(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_8013E134(Actor *);
extern void func_8013E8EC(Actor *);
extern void Obj_TurnToward_8005687C(Actor *, s16, s16, s32, s32);

void func_8013EA4C(Actor *arg0) {
    Vec3s v;
    Vec3s w;

    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013E930(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unk82 != 0) {
        return;
    }
    if ((arg0->unkE0 >> 20) & 1) {
        arg0->unkE0 &= ~0x100000;
        if (arg0->unk81 == 0) {
            arg0->unk80 = 6;
            arg0->unk7F = 14;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            Obj_PlaySE_80055424(arg0, 0x3B);
        }
    }
    switch (arg0->unk80) {
    case 1:
        if (D_800EC410.unk812E == 0x32 && D_800EC410.unk8228->unkA4 != 0) {
            func_80051EB8(arg0, 0);
        } else if (func_8013E888(arg0) != 0) {
            arg0->unk80 = 2;
            arg0->unk7F = 4;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 2:
        func_8013E654(arg0, 0x20, -1);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 10;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        break;
    case 10:
        if (func_800585F0(arg0, func_8013E308(arg0), 0, 1) != 0) {
            arg0->unk80 = 3;
        }
        Obj_ApplyVelocity_80055510(arg0);
        func_8013E654(arg0, 0, 0x12);
        break;
    case 3:
        if (func_8013E888(arg0) == 0) {
            arg0->unk80 = 7;
            arg0->unk8E = 0;
            arg0->unkE0 |= 0x40;
        } else {
            func_8013E814(arg0);
        }
        func_8013E1F4(arg0, 0);
        break;
    case 4:
        func_8013E6A4(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013E7A8(arg0);
        }
        break;
    case 12:
        func_8013E1F4(arg0, 1);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            switch (arg0->unk7F) {
            case 12:
                goto reset;
            case 13:
                arg0->unk7F = 12;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                break;
            }
        }
        break;
    case 11:
        if (arg0->unk5C < arg0->unk88[arg0->unk7F].unk0 + 3 && arg0->unk7F == 8 && !(arg0->unkE0 & 1)) {
            if (func_8005830C(arg0, 0) == 6) {
                arg0->unkE0 |= 1;
            } else {
                arg0->unkB4 = func_80058240(arg0, 0x1F4, arg0->unk24, arg0->unk28, arg0->unk2C, 0, 0x100);
            }
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_80051DEC(arg0);
            if (arg0->unk7F == 8) {
                arg0->unk7F = 9;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            } else if (arg0->unk7F == 9) {
                arg0->unk7F = 10;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            } else if (arg0->unkE0 & 1) {
                func_8013E4C4(arg0, 2);
            } else {
                goto reset;
            }
        }
        break;
    case 5:
    reset:
        arg0->unk80 = 3;
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        break;
    case 6:
        if (arg0->unk7F == 14) {
            if (!(D_800EC410.unk0 & 1)) {
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.x = arg0->unk24 + ((D_800AE9D0 >> 8) - 0x80);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.y = arg0->unk28 - (D_800AE9D0 >> 8);
                D_800AE9D0 = D_800AE9D0 * 5 + 1;
                v.z = arg0->unk2C + ((D_800AE9D0 >> 8) - 0x80);
                w.x = 0;
                w.y = -0x46;
                w.z = 0;
                func_8013D54C(1, arg0->unkCB, &v, &w, 0);
            }
            if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
                arg0->unk7F = 5;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            }
        } else if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2 - 13) {
            func_8013E17C(arg0);
        }
        break;
    case 13:
        func_8013DF2C(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_8013E134(arg0);
            func_80051EB8(arg0, 1);
        }
        break;
    case 7:
        func_8013E8EC(arg0);
        if (func_800585F0(arg0, func_8013E308(arg0), 0, 1) != 0) {
            arg0->unk80 = 8;
            Obj_TurnToward_8005687C(arg0, arg0->unk90[1].x - arg0->unk24, arg0->unk90[1].z - arg0->unk2C, 0, arg0->unkB0);
        }
        Obj_ApplyVelocity_80055510(arg0);
        func_8013E654(arg0, 0, 0x12);
        func_8013E1F4(arg0, 0);
        break;
    case 8:
        func_8013E8EC(arg0);
        func_8013E1F4(arg0, 0);
        if (arg0->unkAE == 0) {
            arg0->unk80 = 9;
            arg0->unk7F = 4;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk2 - 2;
        }
        break;
    case 9:
        arg0->unk5C -= 2;
        if (arg0->unk5C <= arg0->unk88[arg0->unk7F].unk0) {
            arg0->unk7F = 3;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
            arg0->unk80 = 1;
        }
        break;
    }
}
