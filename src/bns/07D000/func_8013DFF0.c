#include "ctx.h"

typedef struct Unk88Entry {
    u16 unk0;
    u16 unk2;
} Unk88Entry;

typedef struct Actor8013DFF0 {
    u8 pad0[0x50];
    u32 unk50;
    u8 pad54[0x5C - 0x54];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    Unk88Entry *unk88;
    u8 pad8C[0xCD - 0x8C];
    u8 unkCD;
    u8 unkCE;
    u8 padCF[0xE0 - 0xCF];
    u32 unkE0;
} Actor8013DFF0;

extern void func_80052600(Actor8013DFF0 *);
extern void func_80052884(Actor8013DFF0 *);

s32 func_8013DFF0(Actor8013DFF0 *arg0) {
    if ((arg0->unk50 >> 0x1C) == 0xB) {
        arg0->unkE0 &= 0xFF3FFFFF;
        arg0->unkCE = arg0->unk7F;
        arg0->unk7F = arg0->unkCD;
        arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        func_80052600(arg0);
        func_80052884(arg0);
        return 1;
    }
    return 0;
}
