#include "ctx.h"

typedef struct {
    u8 pad0[0xAE];
    s16 unkAE;
    u8 padB0[0x2];
    s16 unkB2;
} Actor;

void func_80053A3C(Actor *arg0, s32 arg1) {
    arg0->unkAE = 1;
    if (arg1 != 0) {
        if (arg0->unkB2 < 0x2AA) {
            arg0->unkB2 += 0x22;
        }
    } else {
        arg0->unkB2 -= 0x16;
        if (arg0->unkB2 < 0) {
            arg0->unkB2 = 0;
        }
    }
}
