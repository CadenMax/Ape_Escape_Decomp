#include "ctx.h"

typedef struct Actor8013F1D0 {
    /* 0x00 */ char pad0[0x28];
    /* 0x28 */ s32 unk28;
    /* 0x2C */ char pad2C[0x46 - 0x2C];
    /* 0x46 */ s16 unk46;
    /* 0x48 */ char pad48[0x5C - 0x48];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ char pad5E[0x74 - 0x5E];
    /* 0x74 */ s32 unk74;
    /* 0x78 */ char pad78[0x7E - 0x78];
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81;
    /* 0x82 */ char pad82[0x88 - 0x82];
    /* 0x88 */ u16 *unk88;
    /* 0x8C */ char pad8C[0x96 - 0x8C];
    /* 0x96 */ s16 unk96;
    /* 0x98 */ char pad98[0x9C - 0x98];
    /* 0x9C */ s16 unk9C;
    /* 0x9E */ char pad9E[0xA0 - 0x9E];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ char padA2[0xB0 - 0xA2];
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ char padB2[0xC2 - 0xB2];
    /* 0xC2 */ s16 unkC2;
    /* 0xC4 */ char padC4[0xC8 - 0xC4];
    /* 0xC8 */ u8 unkC8;
    /* 0xC9 */ char padC9[0xE0 - 0xC9];
    /* 0xE0 */ s32 unkE0;
} Actor8013F1D0;

extern s32 D_801438A0;
extern s32 func_80057160(Actor8013F1D0 *, s32, s32);
extern void func_8013EF98(Actor8013F1D0 *, s32);
extern void func_8007CDE8(s32);
extern void func_8013F010(Actor8013F1D0 *);

void func_8013F1D0(Actor8013F1D0 *arg0) {
    arg0->unkB0 = 0x16;
    arg0->unk46 = -0xAF0;
    arg0->unk9C = arg0->unk9C - 0x28A;
    arg0->unkA0 = 0;
    arg0->unk96 = 0;
    if (arg0->unk7E == 0x2C) {
        arg0->unk81 = 0xC;
        arg0->unkC8 = 0xF;
        arg0->unk80 = 1;
        arg0->unk28 = arg0->unk9C;
    } else {
        arg0->unk81 = 4;
        arg0->unkC8 = 0;
        arg0->unk80 = 6;
        arg0->unk28 = arg0->unk9C - 0xC30;
    }
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
    arg0->unkE0 = arg0->unkE0 | 0x2000;
    arg0->unk74 = func_80057160(arg0, 0xB, -1);
    func_8013EF98(arg0, D_801438A0);
    D_801438A0 += 1;
    func_8007CDE8(arg0->unk74);
    func_8013F010(arg0);
    arg0->unkC2 = 0;
}
