#include "ctx.h"

typedef struct Actor {
    u8 unk00[0x94];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    u8 unk9A[0xE0 - 0x9A];
    s32 unkE0;
} Actor;

void func_8013D200(Actor *actor, s16 arg1, s16 arg2) {
    actor->unk96 = -0x2D;
    actor->unk94 = arg1;
    actor->unk98 = arg2;
    actor->unkE0 = (actor->unkE0 & ~0x20) | 0x400;
}
