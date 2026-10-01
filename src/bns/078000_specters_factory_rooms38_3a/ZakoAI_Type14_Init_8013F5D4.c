#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Obj {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
    s16 unk48;
    s16 unk4A;
    char pad4C[0x5C - 0x4C];
    u16 unk5C;
    char pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    char pad81[0x88 - 0x81];
    Entry *unk88;
    char pad8C[0xA0 - 0x8C];
    s16 unkA0;
    char padA2[0xA8 - 0xA2];
    s16 unkA8;
    char padAA[0xB0 - 0xAA];
    s16 unkB0;
    char padB2[0xC8 - 0xB2];
    u8 unkC8;
    char padC9[0xCD - 0xC9];
    u8 unkCD;
    char padCE[0xDC - 0xCE];
    u8 unkDC;
    char padDD[0xE0 - 0xDD];
    u32 unkE0;
} Obj;

void ZakoAI_Type14_Init_8013F5D4(Obj *obj) {
    obj->unkA0 = 0x32;
    obj->unkB0 = 0x88;
    obj->unk44 = 0x3C;
    obj->unkC8 = 6;
    obj->unk48 = 0x201;
    obj->unk4A = -0x7DFD;
    obj->unkCD = 1;
    obj->unkDC = 2;
    obj->unk80 = 1;
    obj->unk46 = 0;
    obj->unkA8 = 0;
    obj->unk7F = 0;
    obj->unkE0 |= 0x200000;
    obj->unk5C = obj->unk88[0].unk0;
}
