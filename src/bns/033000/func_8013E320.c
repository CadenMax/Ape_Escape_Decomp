#include "ctx.h"

typedef struct Actor {
    u8 pad_00[0x24];
    u8 unk24[0x20];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad_4C[0x10];
    s16 unk5C;
    u8 pad_5E[0x21];
    s8 unk7F;
    s8 unk80;
    s8 unk81;
    u8 pad_82[0x6];
    u16 *unk88;
    u8 pad_8C[0x14];
    s16 unkA0;
    u8 pad_A2[0x4];
    s16 unkA6;
    s16 unkA8;
    u8 pad_AA[0x6];
    s16 unkB0;
    u8 pad_B2[0x19];
    s8 unkCB;
    u8 pad_CC[0x14];
    s32 unkE0;
} Actor;

typedef struct UnkStruct {
    u8 pad_00[0x20];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    s16 unk26;
} UnkStruct;

extern s32 D_80141158;
extern s32 D_8014115C;
extern UnkStruct D_80141168;

extern void func_80056D00(Actor *, s16);
extern void func_8013DE98(Actor *);
extern void Collision_Set_80071EA4(s32, UnkStruct *, Actor *);
extern void func_80056BE4(s32, void *, s32);

void func_8013E320(Actor *arg0) {
    arg0->unkA0 = 0x12C;
    arg0->unk44 = 0x12C;
    arg0->unk46 = 0x258;
    arg0->unk4A = -0x4000;
    arg0->unkB0 = 0x16;
    arg0->unk81 = 3;
    D_80141158 = 0;
    arg0->unk48 = 0;
    arg0->unkE0 = (arg0->unkE0 & ~0x1000) | 0x200;
    func_80056D00(arg0, arg0->unkA6);
    D_8014115C = 0x3E8;
    arg0->unkA8 = 0;
    D_80141168.unk20 = 0xA0;
    D_80141168.unk22 = 0x118;
    D_80141168.unk24 = 1;
    D_80141168.unk26 = -0x7EFD;
    func_8013DE98(arg0);
    Collision_Set_80071EA4(5, &D_80141168, arg0);
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    func_80056BE4(0x30, arg0->unk24, arg0->unkCB);
}
