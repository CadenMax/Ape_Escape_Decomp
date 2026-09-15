#include "ctx.h"

typedef struct {
    u8 pad0[0x1E];
    s16 unk1E;
    u8 pad20[0x8];
    s32 unk28;
    u8 pad2C[0x1A];
    s16 unk46;
    u8 pad48[0x36];
    u8 unk7E;
    u8 pad7F[0x61];
    u32 unkE0;
} Actor;

void func_8013D378(Actor *arg0) {
    s32 base;

    if (arg0->unk7E == 0x67) {
        base = 0x118;
    } else if (arg0->unk7E == 0x68) {
        base = 0x8C;
    } else {
        base = 0x46;
    }
    if ((arg0->unkE0 >> 2) & 1) {
        arg0->unk46 = base;
        return;
    }
    arg0->unk46 = (arg0->unk28 - arg0->unk1E) * 2 + base;
}
