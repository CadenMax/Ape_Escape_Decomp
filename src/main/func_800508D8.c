#include "ctx.h"

typedef struct Struct800508D8 {
    /* 0x00 */ char pad0[0x24];
    /* 0x24 */ s32 unk24;
    /* 0x28 */ s32 unk28;
    /* 0x2C */ s32 unk2C;
    /* 0x30 */ char pad30[0x40];
    /* 0x70 */ s16 unk70;
    /* 0x72 */ char pad72[0xC];
    /* 0x7E */ u8 unk7E;
    /* 0x7F */ char pad7F[0xD];
    /* 0x8C */ s16 unk8C;
    /* 0x8E */ char pad8E[0x16];
    /* 0xA4 */ s16 unkA4;
    /* 0xA6 */ s16 unkA6;
    /* 0xA8 */ char padA8[0x23];
    /* 0xCB */ s8 unkCB;
    /* 0xCC */ s8 unkCC;
    /* 0xCD */ char padCD[0x13];
    /* 0xE0 */ s32 unkE0;
} Struct800508D8;

typedef struct Arg800508D8 {
    /* 0x00 */ u8 unk0;
    /* 0x01 */ u8 unk1;
    /* 0x02 */ s16 unk2;
    /* 0x04 */ s16 unk4;
    /* 0x06 */ s16 unk6;
    /* 0x08 */ u16 unk8;
    /* 0x0A */ u16 unkA;
    /* 0x0C */ u16 unkC;
    /* 0x0E */ u16 unkE;
    /* 0x10 */ char pad10[0x6];
    /* 0x16 */ u8 unk16;
} Arg800508D8;

extern s8 D_800E7870[];

extern void func_800583DC(Struct800508D8 *, s32);
extern void func_80050D24(Struct800508D8 *, s32);
extern void func_80057FF0(Struct800508D8 *, s32, s32);

void func_800508D8(Struct800508D8 *arg0, Arg800508D8 *arg1, s32 arg2) {
    arg0->unk7E = arg1->unk0;
    arg0->unk24 = arg1->unk2;
    arg0->unk28 = arg1->unk4;
    arg0->unk2C = arg1->unk6;
    arg0->unkA4 = arg1->unk8;
    arg0->unkA6 = arg1->unkA;
    arg0->unk70 = arg1->unkC;
    arg0->unk8C = 0;
    arg0->unkE0 &= ~8;
    if (arg1->unkE != 0xFFFF) {
        func_800583DC(arg0, arg1->unkE);
    }
    func_80050D24(arg0, arg0->unk7E);
    D_800E7870[arg2] = arg0->unkCB;
    func_80057FF0(arg0, arg0->unk7E, arg0->unkCB);
    arg1->unk16 = 1;
    arg0->unkCC = arg2;
}
