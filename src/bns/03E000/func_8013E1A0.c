#include "ctx.h"

typedef struct AnimData {
    u8 unk0[0x8];
    u16 unk8;
    u16 unkA;
    u16 unkC;
} AnimData;

typedef struct Actor {
    u8 unk0[0x5C];
    s16 unk5C;
    u8 unk5E[0x7F - 0x5E];
    s8 unk7F;
    s8 unk80;
    u8 unk81[0x88 - 0x81];
    AnimData *unk88;
    u8 unk8C[3];
    u8 unk8F;
} Actor;

extern s32 D_801413F0;

void func_8013E1A0(Actor *arg0) {
    switch (D_801413F0) {
    case 0:
        arg0->unk80 = 3;
        arg0->unk7F = 2;
        arg0->unk5C = arg0->unk88->unk8;
        break;
    case 1:
        arg0->unk80 = 4;
        arg0->unk7F = 3;
        arg0->unk5C = arg0->unk88->unkC;
        arg0->unk5C = arg0->unk5C + arg0->unk8F;
        break;
    case 2:
        arg0->unk80 = 5;
        arg0->unk7F = 3;
        arg0->unk5C = arg0->unk88->unkC;
        arg0->unk5C = arg0->unk5C + arg0->unk8F;
        break;
    }
}
