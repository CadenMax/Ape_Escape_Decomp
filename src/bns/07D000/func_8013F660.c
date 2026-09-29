#include "ctx.h"

typedef struct Sub8013F660 {
    u8 pad0[0xC];
    u16 unkC;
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

extern void func_80052058(Obj8013F660 *, s32);
extern void func_8013EB94(Obj8013F660 *, s32);
extern void Obj_TurnToward_8005687C(Obj8013F660 *, s16, s16, s32, s32);
extern void Obj_Countdown_800558AC(Obj8013F660 *, s32);

void func_8013F660(Obj8013F660 *arg0) {
    if (arg0->unk80 != 0xF) {
        arg0->unk80 = 0xF;
        arg0->unk7F = 3;
        arg0->unk5C = arg0->unk88->unkC;
        arg0->unk98 = 0;
        arg0->unk96 = 0;
        arg0->unk94 = 0;
        func_80052058(arg0, 0x3F);
        arg0->unk82 = 0;
        arg0->unkB0 = 0x5B;
        arg0->unk28 = arg0->unk9C + 0x538;
        func_8013EB94(arg0, 5);
        Obj_TurnToward_8005687C(arg0, arg0->unk9A - arg0->unk24, arg0->unk9E - arg0->unk2C, 0, arg0->unkB0);
        Obj_Countdown_800558AC(arg0, 0x14);
    }
}
