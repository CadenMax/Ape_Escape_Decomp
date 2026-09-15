#include "ctx.h"

typedef struct {
    u8 pad0[0xAA];
    s16 unkAA;
    u8 padAC[0x34];
    u32 unkE0;
} Actor;

void func_80055A08(Actor *arg0, s16 arg1) {
    if ((arg0->unkE0 >> 19) & 1) {
        arg0->unkAA = (arg0->unkAA - (arg1 << 12) / 1440 + 0x1000) % 0x1000;
    } else {
        arg0->unkAA = (arg0->unkAA + (arg1 << 12) / 1440) % 0x1000;
    }
}
