#include "ctx.h"

typedef struct {
    u8 pad0[0x5C];
    u16 unk5C;
    s16 unk5E;
    u8 pad60[0x1F];
    u8 unk7F;
    u8 unk80;
    u8 unk81;
    u8 pad82[0x6];
    u16 *unk88;
    u8 pad8C[0x43];
    u8 unkCF;
    u8 padD0[0x10];
    u32 unkE0;
} Actor;

void func_8014020C(Actor *arg0) {
    if (arg0->unk81 != 0) {
        if (arg0->unkCF == 1) {
            if (!(arg0->unkE0 & 1)) {
                arg0->unkE0 |= 1;
                arg0->unk80 = 2;
                arg0->unk7F = 0;
                arg0->unk5C = arg0->unk88[0];
            } else {
                arg0->unkE0 &= ~1;
                arg0->unk80 = 2;
                arg0->unk7F = 1;
                arg0->unk5C = arg0->unk88[2];
            }
        }
    } else {
        arg0->unk5E = 2;
    }
}
