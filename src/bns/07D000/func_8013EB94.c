#include "ctx.h"

typedef struct Sub8013F660 {
    u8 pad0[0xC];
    u16 unkC;
    u8 padE[0x10 - 0xE];
    u16 unk10;
    u16 unk12;
} Sub8013F660;

typedef struct Obj8013F660 {
    u8 pad0[0x24];
    u16 unk24;
    s32 unk28;
    u16 unk2C;
    u8 pad2E[0x5C - 0x2E];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 unk80;
    u8 pad81;
    u8 unk82;
    u8 pad83[0x88 - 0x83];
    Sub8013F660 *unk88;
    u8 pad8C[0x94 - 0x8C];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u16 unk9A;
    s16 unk9C;
    u16 unk9E;
    u8 padA0[0xB0 - 0xA0];
    s16 unkB0;
} Obj8013F660;

void func_8013EB94(Obj8013F660 *arg0, s32 arg1) {
    Sub8013F660 *temp_v1;

    temp_v1 = arg0->unk88;
    arg0->unk98 = 0;
    arg0->unk96 = 0;
    arg0->unk94 = 0;
    arg0->unk7F = 3;
    arg0->unk5C = temp_v1->unkC;
    arg0->unk96 = -(arg1 * (s16) ((temp_v1->unk12 + 5) - temp_v1->unk10 - 1)) / 2;
}
