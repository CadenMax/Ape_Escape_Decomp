#include "ctx.h"

typedef struct {
    u8 pad0[0x1E];
    s16 unk1E;
    u8 pad20[0x8];
    s32 unk28;
    u8 pad2C[0x1A];
    s16 unk46;
    u8 pad48[0x98];
    u32 unkE0;
} Actor;

void func_8013D474(Actor *arg0) {
    if ((arg0->unkE0 >> 2) & 1) {
        arg0->unk46 = 0xF0;
        return;
    }
    arg0->unk46 = ((arg0->unk28 - arg0->unk1E) + 0x78) * 2;
}
