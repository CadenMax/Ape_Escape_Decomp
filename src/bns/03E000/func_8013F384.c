#include "ctx.h"

typedef struct AnimEntry {
    u16 unk0;
    u16 unk2;
} AnimEntry;

typedef struct Actor {
    u8 pad00[0x50];
    u32 unk50;
    u8 pad54[0x5C - 0x54];
    s16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    AnimEntry *unk88;
    u8 pad8C[0xCD - 0x8C];
    u8 unkCD;
    u8 unkCE;
    u8 padCF[0xE0 - 0xCF];
    u32 unkE0;
} Actor;

extern void func_80052600(Actor *);
extern void func_80052884(Actor *);

s32 func_8013F384(Actor *arg0) {
    if ((arg0->unk50 >> 0x1C) == 0xB) {
        arg0->unkE0 = arg0->unkE0 & 0xFF3FFFFF;
        arg0->unkCE = arg0->unk7F;
        arg0->unk7F = arg0->unkCD;
        arg0->unk5C = arg0->unk88[arg0->unk7F].unk0;
        func_80052600(arg0);
        func_80052884(arg0);
        return 1;
    }
    return 0;
}
