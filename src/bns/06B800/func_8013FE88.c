#include "ctx.h"

typedef struct SubB4 {
    char pad0[0x20];
    s16 unk20;
    s16 unk22;
} SubB4;

typedef struct Entity {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x46 - 0x2C];
    s16 unk46;
    char pad48[0x5C - 0x48];
    s16 unk5C;
    char pad5E[0x74 - 0x5E];
    s32 unk74;
    char pad78[0x7F - 0x78];
    s8 unk7F;
    s8 unk80;
    s8 unk81;
    char pad82[0x88 - 0x82];
    u16 *unk88;
    char pad8C[0x9C - 0x8C];
    u16 unk9C;
    char pad9E[0xA0 - 0x9E];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xB4 - 0xB2];
    SubB4 *unkB4;
    char padB8[0xC8 - 0xB8];
    s8 unkC8;
    char padC9[0xCB - 0xC9];
    s8 unkCB;
    char padCC[0xE0 - 0xCC];
    s32 unkE0;
} Entity;

extern s32 D_80143898;
extern s32 D_8014389C;
extern s32 D_801438A0;
extern s32 D_801438A8;

extern void func_8013EF98(Entity *, s32);
extern s32 func_80057160(Entity *, s32, s32);
extern void func_8007CDE8(s32 *);
extern void func_80056BE4(s32, s32, s32);

void func_8013FE88(Entity *arg0) {
    s32 i;

    arg0->unkB0 = 0x5B;
    arg0->unkC8 = 0xC;
    arg0->unk46 = -0x960;
    arg0->unk81 = 0x18;
    D_80143898 = 1;
    D_8014389C = 4;
    arg0->unkA0 = 0;
    D_801438A0 = 1;
    arg0->unk9C -= 0x1F4;
    arg0->unk28 = (s16) arg0->unk9C;
    func_8013EF98(arg0, 0);
    arg0->unkB4->unk20 = 0x10E;
    arg0->unkB4->unk22 = 0x1D6;
    arg0->unkE0 |= 0x2000;
    arg0->unk74 = func_80057160(arg0, 9, -1);
    func_8007CDE8(&D_801438A8);
    for (i = 0; i < 4; i++) {
        func_80056BE4(0x70, 0, arg0->unkCB);
    }
    func_80056BE4(0x30, 0, arg0->unkCB);
    arg0->unk80 = 1;
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
}
