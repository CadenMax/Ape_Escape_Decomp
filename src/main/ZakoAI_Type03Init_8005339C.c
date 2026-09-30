#include "ctx.h"

typedef struct Unk5339C {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ u8 pad4C[0x5C - 0x4C];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ u8 pad5E[0x7E - 0x5E];
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81;
    /* 0x82 */ u8 pad82[0x88 - 0x82];
    /* 0x88 */ u16 *unk88;
    /* 0x8C */ u8 pad8C[0xA0 - 0x8C];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ u8 padA2[0xA8 - 0xA2];
    /* 0xA8 */ s16 unkA8;
    /* 0xAA */ u8 padAA[0xB0 - 0xAA];
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ u8 padB2[0xC8 - 0xB2];
    /* 0xC8 */ u8 unkC8;
    /* 0xC9 */ u8 padC9[0xCD - 0xC9];
    /* 0xCD */ u8 unkCD;
    /* 0xCE */ u8 padCE[0xDC - 0xCE];
    /* 0xDC */ u8 unkDC;
    /* 0xDD */ u8 padDD[0xE0 - 0xDD];
    /* 0xE0 */ s32 unkE0;
} Unk5339C;

void ZakoAI_Type03Init_8005339C(Unk5339C *arg0) {
    s32 temp;

    arg0->unkA0 = 0x32;
    arg0->unkA8 = 8;
    arg0->unkB0 = 0x5B;
    arg0->unk48 = 1;
    arg0->unk4A = -0x3EFD;
    arg0->unk44 = 0x5A;
    arg0->unk46 = 0xE4;
    temp = arg0->unk7E;
    arg0->unkCD = 2;
    arg0->unkE0 |= 0x10000;
    switch (temp) {
    case 0xE:
        arg0->unk48 = 0;
        arg0->unk4A = -0x3EFF;
        break;
    case 0x49:
        arg0->unkC8 = 5;
        arg0->unk81 = 5;
        arg0->unkDC = 2;
        break;
    case 0x3:
        arg0->unkDC = 0;
        break;
    }
    arg0->unk7F = 0;
    arg0->unk5C = *arg0->unk88;
}
