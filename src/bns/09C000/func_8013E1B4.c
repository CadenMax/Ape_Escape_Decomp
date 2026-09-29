#include "ctx.h"

typedef struct Actor {
    char pad0[0x9A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
    char padA6[0xE0 - 0xA6];
    s32 unkE0;
} Actor;

extern s32 Player_WithinXZ_80057114(s32 x, s32 y, s32 z);

void func_8013E1B4(Actor *arg0) {
    if (arg0->unkE0 & 1) {
        if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA4) == 0) {
            arg0->unkE0 &= ~1;
        }
    }
}
