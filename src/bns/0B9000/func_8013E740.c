#include "ctx.h"

typedef struct Actor {
    char unk00[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x64];
    s16 unk94;
    s16 unk96;
    s16 unk98;
    s16 unk9A;
    s16 unk9C;
    char unk9E[0xA];
    s16 unkA8;
} Actor;

void func_8013E740(Actor *arg0) {
    s32 temp;

    arg0->unkA8 -= 0x46;
    if (arg0->unkA8 < 0) {
        arg0->unkA8 = 0;
    }
    temp = arg0->unkA8 >> 3;
    arg0->unk24 += (arg0->unk94 * temp) >> 12;
    arg0->unk9C += (arg0->unk96 * temp) >> 12;
    arg0->unk2C += (arg0->unk98 * temp) >> 12;
}
