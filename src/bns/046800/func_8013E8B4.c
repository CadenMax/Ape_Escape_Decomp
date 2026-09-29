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
    /* 0xCE */ char padCE[0xD4 - 0xCE];
    /* 0xD4 */ s16 unkD4;
    /* 0xD6 */ char padD6[0xDC - 0xD6];
    /* 0xDC */ u8 unkDC;
    /* 0xDD */ char padDD[0xE0 - 0xDD];
    /* 0xE0 */ u32 unkE0;
} Actor;


extern void func_8013E834(Actor *);
extern void func_80058154(Actor *, s16);
extern void Obj_PlaySE_80055424(Actor *, s32);
extern void func_80051F3C(Actor *);
extern void func_8013E3F4(Actor *);
extern void func_8013E518(Actor *);
extern void func_8013E6E4(Actor *);
extern void func_8013E67C(Actor *);
extern s32 func_80057014(Actor *, s32);
extern void func_80055694(Actor *, s16, s32);

void func_8013E8B4(Actor *arg0) {
    if (((arg0->unkE0 >> 3) & 1) == 0) {
        func_8013E834(arg0);
        arg0->unkE0 |= 8;
    }
    func_80058154(arg0, arg0->unk44);
    if (arg0->unk82 != 0) {
        if (((arg0->unkE0 >> 10) & 1) == 0) {
            arg0->unkE0 = (arg0->unkE0 & ~0xC00000) | 0x400000;
            arg0->unkD4 = (arg0->unkD4 + 0x1B8) % 0x1000;
        } else {
            arg0->unkE0 &= ~0xC00000;
        }
        return;
    }
    if ((arg0->unkE0 >> 20) & 1) {
        arg0->unkE0 &= ~0x100000;
        Obj_PlaySE_80055424(arg0, 0x15);
        func_80051F3C(arg0);
    }
    func_8013E3F4(arg0);
    switch (arg0->unk80) {
    case 1:
        func_8013E518(arg0);
        break;
    case 2:
        func_8013E6E4(arg0);
        break;
    case 3:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 4;
            arg0->unk7F = 2;
            arg0->unk5C = arg0->unk88[2].unk0;
        }
        break;
    case 4:
        func_8013E67C(arg0);
        if (func_80057014(arg0, 0x200) == 0) {
            arg0->unk80 = 5;
            arg0->unk7F = 3;
            arg0->unk5C = arg0->unk88[3].unk0;
            arg0->unkE0 &= ~0x80;
            arg0->unk46 = 0x3C;
        }
        break;
    case 5:
        if (arg0->unk5C >= arg0->unk88[arg0->unk7F].unk2) {
            arg0->unk80 = 1;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0].unk0;
            func_80055694(arg0, arg0->unkA8, 0x400);
        }
        break;
    }
}
