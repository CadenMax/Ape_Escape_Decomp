#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    char pad0[0x24];
    u16 unk24;
    u16 unk26;
    s32 unk28;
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
    char pad8C[0x96 - 0x8C];
    s16 unk96;
    char pad98[0x9A - 0x98];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[0xA4 - 0xA0];
    s16 unkA4;
    char padA6[0xC8 - 0xA6];
    u8 unkC8;
    char padC9[0xE0 - 0xC9];
    u32 unkE0;
} Actor;

extern s32 D_800EC2C8;

extern void func_8013F3D0(Actor *);
extern void func_80058154(Actor *, s16);
extern void func_8013F184(Actor *);
extern void func_8013E260(Actor *);
extern void func_8013E824(Actor *);
extern s32 func_8013E848(Actor *);
extern void func_8013F264(Actor *);
extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_80051E54(Actor *);
extern void func_8013DD24(Actor *);
extern void func_8005218C(Actor *);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_8006B450(s16, s16, s16);
extern void func_8013E010(Actor *);
extern void func_80051EB8(Actor *, s32);
extern s32 Player_WithinXZ_80057114(s16, s16, s16);
extern void func_80051DEC(Actor *);
extern void func_8005698C(Actor *);
extern void func_800570F4(Actor *, s32);
extern s32 func_800564AC(Actor *);
extern void func_8013DCD4(Actor *);
extern void func_8013E980(Actor *);
extern s32 func_8013EABC(Actor *);
extern void func_8013E99C(Actor *);
extern void func_8013EAF4(Actor *);
extern void func_8013E580(Actor *);
extern void func_8013E220(Actor *);
extern void func_8013E3B4(Actor *);
extern void func_8013EBD4(Actor *);
extern void func_8013EB58(Actor *);
extern void func_8013E6F4(Actor *);
extern void func_8013EC88(Actor *);
extern void func_8013EE4C(Actor *);

void func_8013F4F4(Actor *arg0) {
    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013F3D0(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    func_8013F184(arg0);
    if (arg0->unk82 != 0) {
        func_8013E260(arg0);
        func_8013E824(arg0);
        return;
    }
    if (func_8013E848(arg0) != 0) {
        return;
    }
    switch (arg0->unk80) {
    case 12:
        if (arg0->unk88[arg0->unk7F].unk0 + 2 < arg0->unk5C) {
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        }
        func_8013F264(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 13;
            func_80051E54(arg0);
            Obj_Countdown_800558AC(arg0, 0x3C);
            func_8013DD24(arg0);
            arg0->unkC8 = 0;
            func_8005218C(arg0);
            Obj_PlaySE_80055424(arg0, 0x4D);
            func_8006B450(arg0->unk24, arg0->unk28, arg0->unk2C);
        }
        break;
    case 13:
        func_8013E010(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_80051EB8(arg0, 1);
        }
        break;
    case 8:
        if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA4) != 0) {
            if (((arg0->unk9C - D_800EC2C8) < 0 ? -(arg0->unk9C - D_800EC2C8) : (arg0->unk9C - D_800EC2C8)) < 200) {
                arg0->unk80 = 9;
                arg0->unk7F = 10;
                arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
                arg0->unkC8 = 12;
                arg0->unk96 = 0;
                func_80051DEC(arg0);
            }
        }
        break;
    case 9:
        func_8005698C(arg0);
        arg0->unk96 += 7;
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk0 + 0x28);
        if (func_800564AC(arg0) != 0) {
            arg0->unk80 = 10;
            Obj_PlaySE_80055424(arg0, 0x4B);
            Obj_PlaySE_80055424(arg0, 0x8D);
            func_8013DCD4(arg0);
        }
        break;
    case 10:
        func_8005698C(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013E980(arg0);
        }
        break;
    case 1:
        if (func_8013EABC(arg0) == 0) {
            arg0->unk80 = 11;
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        } else {
            func_8005698C(arg0);
            func_8013E99C(arg0);
        }
        break;
    case 11:
        func_8013EAF4(arg0);
        break;
    case 5:
        func_8005698C(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2 - 0x12) {
            arg0->unk80 = 6;
            Obj_Countdown_800558AC(arg0, 5);
            Obj_PlaySE_80055424(arg0, 0x8E);
        }
        break;
    case 6:
        func_8005698C(arg0);
        func_8013E580(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 7;
            Obj_Countdown_800558AC(arg0, 0x22);
            func_8013E220(arg0);
            func_8013E3B4(arg0);
        }
        break;
    case 7:
        func_8013E580(arg0);
        func_800570F4(arg0, arg0->unk88[arg0->unk7F].unk2);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_8013E980(arg0);
            func_8013E260(arg0);
        }
        break;
    case 2:
        func_8013E580(arg0);
        func_8013EBD4(arg0);
        if (arg0->unk7F != 2) {
            arg0->unk5C++;
        }
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013EB58(arg0);
        }
        break;
    case 3:
        arg0->unk5C++;
        func_8013E6F4(arg0);
        func_8013E580(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013E260(arg0);
            func_8013E980(arg0);
            func_8013E260(arg0);
        }
        break;
    case 4:
        func_8013EC88(arg0);
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            func_8013EE4C(arg0);
        }
        break;
    }
}
