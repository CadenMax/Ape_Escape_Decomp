#include "ctx.h"

typedef struct Unk8013D088 {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u8 pad2[6];
    /* 0x08 */ u16 unk8;
} Unk8013D088;

typedef struct Unk8013D000 {
    /* 0x000 */ u8 pad0[0x44];
    /* 0x044 */ s16 unk44;
    /* 0x046 */ u8 pad46[2];
    /* 0x048 */ s16 unk48;
    /* 0x04A */ s16 unk4A;
    /* 0x04C */ u8 pad4C[0x10];
    /* 0x05C */ s16 unk5C;
    /* 0x05E */ u8 pad5E[0x20];
    /* 0x07E */ u8 unk7E;
    /* 0x07F */ s8 unk7F;
    /* 0x080 */ s8 unk80;
    /* 0x081 */ s8 unk81;
    /* 0x082 */ u8 pad82[6];
    /* 0x088 */ Unk8013D088 *unk88;
    /* 0x08C */ u8 pad8C[0x14];
    /* 0x0A0 */ s16 unkA0;
    /* 0x0A2 */ u8 padA2[0xE];
    /* 0x0B0 */ s16 unkB0;
    /* 0x0B2 */ u8 padB2[0x16];
    /* 0x0C8 */ s8 unkC8;
    /* 0x0C9 */ u8 padC9[4];
    /* 0x0CD */ s8 unkCD;
    /* 0x0CE */ u8 padCE[0xE];
    /* 0x0DC */ s8 unkDC;
} Unk8013D000;

extern void func_80052058(Unk8013D000 *, s32);
extern void func_80052154(Unk8013D000 *, s32);

void func_8013D000(Unk8013D000 *arg0) {
    s32 temp;

    func_80052058(arg0, 0x69);
    func_80052154(arg0, 0x69);
    temp = arg0->unk7E;
    arg0->unkB0 = 0x5B;
    arg0->unkCD = 2;
    arg0->unk48 = 1;
    switch (temp) {
    case 0x67:
        arg0->unkC8 = 0x10;
        arg0->unk44 = 0x6E;
        arg0->unkA0 = 0x50;
        arg0->unk4A = -0x7DFD;
        arg0->unk81 = 0x1E;
        arg0->unk80 = 1;
        arg0->unk7F = 0;
        arg0->unk5C = arg0->unk88->unk0;
        break;
    case 0x68:
        arg0->unkC8 = 0xC;
        arg0->unk44 = 0x37;
        arg0->unkA0 = 0x28;
        arg0->unk4A = -0x7DFE;
        arg0->unk81 = 0x14;
        arg0->unk80 = 2;
        arg0->unk7F = 2;
        arg0->unk5C = arg0->unk88->unk8;
        break;
    case 0x69:
        arg0->unkC8 = 7;
        arg0->unk44 = 0x1B;
        arg0->unkA0 = 0x14;
        arg0->unk4A = -0x7EFD;
        arg0->unk81 = 2;
        arg0->unkDC = 0;
        arg0->unk80 = 2;
        arg0->unk7F = 2;
        arg0->unk5C = arg0->unk88->unk8;
        break;
    }
}
