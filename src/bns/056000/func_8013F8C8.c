#include "ctx.h"

typedef struct Entry {
    u16 unk0;
    u16 unk2;
} Entry;

typedef struct Actor {
    u8 pad0[0x50];
    u32 unk50;
    u8 pad54[0x5C - 0x54];
    u16 unk5C;
    u8 pad5E[0x7F - 0x5E];
    u8 unk7F;
    u8 pad80[0x88 - 0x80];
    Entry *unk88;
    u8 pad8C[0xCD - 0x8C];
    u8 unkCD;
    u8 unkCE;
    u8 padCF[0xE0 - 0xCF];
    u32 unkE0;
} Actor;

extern void func_800573C0(Actor *, int, int, int);
extern void func_80052600(Actor *);
extern void func_80052884(Actor *);

void func_8013F8C8(Actor *a) {
    if (((a->unk50 >> 0x1C) == 0xB) && !((a->unkE0 >> 1) & 1)) {
        a->unkCE = a->unk7F;
        a->unk7F = a->unkCD;
        a->unk5C = a->unk88[a->unk7F].unk0;
        func_800573C0(a, 0, 0, 0);
        func_80052600(a);
        func_80052884(a);
    }
}
