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
    /* 0x5E */ char pad5E[0x7D - 0x5E];
    /* 0x7D */ u8 unk7D;
    char pad7E;
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81;
    /* 0x82 */ u8 unk82;
    /* 0x83 */ char pad83[0x88 - 0x83];
    /* 0x88 */ Entry *unk88;
    /* 0x8C */ char pad8C[0x8F - 0x8C];
    /* 0x8F */ u8 unk8F;
    /* 0x90 */ char pad90[0x9A - 0x90];
    /* 0x9A */ s16 unk9A;
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ s16 unk9E;
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ char padA2[2];
    /* 0xA4 */ s16 unkA4;
    char padA6[2];
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ char padAA[0xAE - 0xAA];
    /* 0xAE */ s16 unkAE;
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ char padB2[0xBC - 0xB2];
    /* 0xBC */ s16 unkBC;
    /* 0xBE */ s16 unkBE;
    /* 0xC0 */ s16 unkC0;
    /* 0xC2 */ s16 unkC2;
    char padC4[0xC8 - 0xC4];
    /* 0xC8 */ u8 unkC8;
    /* 0xC9 */ u8 unkC9;
    /* 0xCA */ char padCA[0xCD - 0xCA];
    /* 0xCD */ u8 unkCD;
    /* 0xCE */ char padCE[0xDC - 0xCE];
    /* 0xDC */ u8 unkDC;
    /* 0xDD */ u8 unkDD;
    char padDE[2];
    /* 0xE0 */ u32 unkE0;
} Actor;

extern u16 D_800AE9D0;
#define RND() (D_800AE9D0 = D_800AE9D0 * 5 + 1)

typedef struct Cam {
    u8 pad[0x24];
    s32 x, y, z;
} Cam;

extern Cam D_800EC2A0_player;
extern s32 D_800EC410;
extern s32 D_80144850;

extern s32 Obj_Countdown_800558AC(Actor *, s32);
extern void func_80052058(Actor *, s32);
extern s32 func_80141840(Actor *, s32);
extern void func_801419F0(Actor *);
extern void func_80141C1C(Actor *);
extern void func_8014173C(Actor *, s32);
extern void func_80141998(Actor *);
extern void func_80141AF8(Actor *, s32, s32, s32);
extern s32 func_801418D8(Actor *, s32);
extern void func_80141C74(Actor *);
extern void func_80141A98(Actor *);

void func_80141CFC(Actor *arg0) {
    if (((arg0->unkE0 >> 3) & 1) == 0) {
        arg0->unkB0 = 0x5B;
        D_80144850 = -0x365;
        arg0->unkA0 = 0;
        arg0->unkC2 = 0;
        arg0->unkA8 = 0;
        arg0->unk7F = 0;
        arg0->unkE0 = (arg0->unkE0 & ~0xC00000) | 0x400000;
        arg0->unk5C = arg0->unk88[0].unk0;
        arg0->unk5C = (arg0->unk88[arg0->unk7F].unk2 * (RND() >> 8)) / 255;
        func_80052058(arg0, 0xA9);
        Obj_Countdown_800558AC(arg0, (RND() >> 9) + 0x40);
        arg0->unkE0 |= 8;
    }
    switch (arg0->unk80) {
    case 1:
        if (func_80141840(arg0, 1) != 0) {
            func_801419F0(arg0);
        } else {
            func_80141C1C(arg0);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 2;
            arg0->unk7F = 1;
            arg0->unk5C = arg0->unk88[1].unk0;
            Obj_Countdown_800558AC(arg0, 0xF);
        }
        break;
    case 2:
        if (func_80141840(arg0, 1) != 0) {
            func_801419F0(arg0);
            func_8014173C(arg0, 2);
        } else {
            func_8014173C(arg0, D_800EC410 & 1);
            func_80141C1C(arg0);
        }
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_80141998(arg0);
            func_8014173C(arg0, 2);
        }
        break;
    case 3:
        if (func_80141840(arg0, 0) == 0) {
            arg0->unk80 = 5;
            Obj_Countdown_800558AC(arg0, 0xA);
        } else {
            func_80141AF8(arg0, D_800EC2A0_player.x, D_800EC2A0_player.y, D_800EC2A0_player.z);
            if (func_801418D8(arg0, 0x96) != 0) {
                arg0->unk80 = 4;
                arg0->unk7F = 1;
                arg0->unk5C = arg0->unk88[1].unk0;
                arg0->unkE0 &= ~1;
                Obj_Countdown_800558AC(arg0, 0x1E);
                arg0->unkA8 = 0;
            }
        }
        break;
    case 4:
        func_8014173C(arg0, D_800EC410 & 1);
        func_80141C74(arg0);
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            arg0->unk80 = 5;
            arg0->unk7F = 0;
            arg0->unk5C = arg0->unk88[0].unk0;
            func_8014173C(arg0, 2);
            Obj_Countdown_800558AC(arg0, 0x3C);
        }
        break;
    case 5:
        if (Obj_Countdown_800558AC(arg0, -1) == 0) {
            func_80141998(arg0);
        }
        break;
    }
    func_80141A98(arg0);
}
