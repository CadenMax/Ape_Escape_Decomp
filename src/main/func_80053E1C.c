#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7C - 0x5E];
    s8 unk7C;
    char pad7D;
    u8 unk7E;
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0xA0 - 0x8C];
    s16 unkA0;
    char padA2[0xB0 - 0xA2];
    s16 unkB0;
    char padB2[0xCD - 0xB2];
    u8 unkCD;
    char padCE[0xDC - 0xCE];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Actor;

void func_80053E1C(Actor *arg0) {
    arg0->unkA0 = 0x32;
    arg0->unkB0 = 0xB6;
    arg0->unk4A = -0x7DFE;
    arg0->unk44 = 100;
    arg0->unk46 = 0xE4;
    arg0->unk48 = 1;
    arg0->unk7C = -1;
    arg0->unkDC = 2;
    arg0->unkE0 &= ~0x1000;
    arg0->unkCD = 1;
    if (arg0->unk7E == 0x31) {
        arg0->unkE0 = (arg0->unkE0 & ~0x3000000) | 0x2000000;
    }
    arg0->unk80 = 9;
    arg0->unk7F = 4;
    arg0->unk5C = arg0->unk88[4].unk0;
}
