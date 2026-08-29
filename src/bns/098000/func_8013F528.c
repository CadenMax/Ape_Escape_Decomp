#include "ctx.h"

typedef struct Sub8013F528 {
    u8 pad0[0xC];
    u16 unkC;
} Sub8013F528;

typedef struct Obj8013F528 {
    u8 pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    u8 pad4C[0x5C - 0x4C];
    s16 unk5C;
    u8 pad5E[0x7C - 0x5E];
    s8 unk7C;
    s8 unk7D;
    s8 unk7E;
    s8 unk7F;
    s8 unk80;
    s8 unk81;
    u8 pad82[0x88 - 0x82];
    Sub8013F528 *unk88;
    u8 pad8C[0xA0 - 0x8C];
    s16 unkA0;
    u8 padA2[0xB0 - 0xA2];
    s16 unkB0;
    u8 padB2[0xC8 - 0xB2];
    s8 unkC8;
    u8 padC9[0xCD - 0xC9];
    s8 unkCD;
    u8 padCE[0xE0 - 0xCE];
    s32 unkE0;
} Obj8013F528;

extern s32 D_80140D40;
extern s32 D_80140D48;
extern Obj8013F528 *D_80140D4C;
extern void func_8013F4D4(Obj8013F528 *, s32);

void func_8013F528(Obj8013F528 *arg0) {
    arg0->unkA0 = 0xB4;
    arg0->unkB0 = 0x2D;
    arg0->unk48 = 1;
    arg0->unk4A = -0x7EFD;
    arg0->unk44 = 0x8C;
    arg0->unk46 = 0x168;
    arg0->unk7D = 0xA;
    arg0->unk81 = 0xE;
    arg0->unkCD = 3;
    arg0->unkC8 = 0xF;
    arg0->unk7C = -1;
    D_80140D40 = 1;
    D_80140D48 = 1;
    arg0->unkE0 = arg0->unkE0 & ~0x1000;
    func_8013F4D4(arg0, 0xB1);
    arg0->unk80 = 1;
    arg0->unk7F = 3;
    D_80140D4C = arg0;
    arg0->unk5C = arg0->unk88->unkC;
}
