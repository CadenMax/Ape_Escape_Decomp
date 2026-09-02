#include "ctx.h"

typedef struct SubB {
    /* 0x00 */ u16 unk0;
    /* 0x02 */ u16 unk2;
    /* 0x04 */ u16 unk4;
    /* 0x06 */ u16 unk6;
    /* 0x08 */ u16 unk8;
} SubB;

typedef struct EntityA {
    /* 0x00 */ u8 pad0[0x44];
    /* 0x44 */ s16 unk44;
    /* 0x46 */ s16 unk46;
    /* 0x48 */ s16 unk48;
    /* 0x4A */ s16 unk4A;
    /* 0x4C */ u8 pad4C[0x10];
    /* 0x5C */ s16 unk5C;
    /* 0x5E */ u8 pad5E[0x20];
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ u8 unk7F;
    /* 0x80 */ u8 unk80;
    /* 0x81 */ u8 unk81;
    /* 0x82 */ u8 pad82[6];
    /* 0x88 */ SubB *unk88;
    /* 0x8C */ u8 pad8C[0x14];
    /* 0xA0 */ s16 unkA0;
    /* 0xA2 */ u8 padA2[0xE];
    /* 0xB0 */ s16 unkB0;
    /* 0xB2 */ u8 padB2[0x16];
    /* 0xC8 */ u8 unkC8;
    /* 0xC9 */ u8 padC9[4];
    /* 0xCD */ u8 unkCD;
    /* 0xCE */ u8 padCE[0xE];
    /* 0xDC */ u8 unkDC;
} EntityA;

extern void func_80052058(EntityA *, int);
extern void func_80052154(EntityA *, int);

void func_8013FA08(EntityA *arg0) {
    int temp;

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
