#include "ctx.h"

typedef struct Actor {
    char unk00[0x46];
    s16 unk46;
    char unk48[0xE0 - 0x48];
    s32 unkE0;
} Actor;

extern s32 func_80056ECC(Actor *arg0, s32 arg1);

void func_8013D444(Actor *arg0) {
    s32 temp;

    temp = func_80056ECC(arg0, 0x96);
    if (temp == 0) {
        temp = 0x3C;
    } else {
        temp = -0x3C;
    }
    arg0->unk46 = temp;
    if (func_80056ECC(arg0, 0x64) != 0) {
        arg0->unkE0 = arg0->unkE0 | 0x80;
    } else {
        arg0->unkE0 = arg0->unkE0 & ~0x80;
    }
}
