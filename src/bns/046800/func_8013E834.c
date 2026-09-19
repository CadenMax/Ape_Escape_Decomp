#include "ctx.h"

typedef struct {
    u8 pad0[0x44];
    s16 unk44, unk46, unk48, unk4A;
    u8 pad4C[0x10];
    u16 unk5C;
    u8 pad5E[0x21];
    u8 unk7F, unk80;
    u8 pad81[7];
    u16 *unk88;
    u8 pad8C[0x14];
    s16 unkA0;
    u8 padA2[6];
    s16 unkA8;
    u8 padAA[6];
    s16 unkB0;
    u8 padB2[0x16];
    u8 unkC8;
    u8 padC9[4];
    u8 unkCD;
    u8 padCE[0xE];
    u8 unkDC;
    u8 padDD[3];
    u32 unkE0;
} Actor;

void func_8013E834(Actor *obj) {
    obj->unkA0 = 50;
    obj->unkB0 = 91;
    obj->unk44 = 50;
    obj->unk4A = 0x8204;
    obj->unk48 = 0x600;
    obj->unk46 = 60;
    obj->unkE0 &= ~0x10000;
    obj->unkE0 &= ~0x1000;
    obj->unkCD = 2;
    obj->unkE0 |= 0x200000;
    obj->unkDC = 0;
    obj->unk7F = 0;
    obj->unk5C = *obj->unk88;
    obj->unkA8 = 35;
}
