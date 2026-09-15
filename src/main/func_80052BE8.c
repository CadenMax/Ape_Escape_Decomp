#include "ctx.h"

typedef struct {
    u8 pad0[0x50];
    u32 unk50;
    u8 pad54[0xA];
    s16 unk5E;
    u8 pad60[0x80];
    u32 unkE0;
} Actor;

void func_80052BE8(Actor *arg0) {
    if ((arg0->unk50 >> 28) == 0xB) {
        if ((arg0->unkE0 & 0x28000) == 0x8000) {
            arg0->unk5E = 2;
        } else {
            arg0->unk5E = 0;
        }
        if ((arg0->unkE0 >> 17) & 1) {
            arg0->unk50 = 0;
        }
        arg0->unkE0 |= 0x20000;
    } else {
        arg0->unk5E = 0;
        arg0->unkE0 &= ~0x20000;
    }
}
