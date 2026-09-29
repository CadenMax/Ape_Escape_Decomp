#include "ctx.h"

typedef struct Actor {
    char pad0[0x80];
    /* 0x80 */ s8 unk80;
    char pad81[0x19];
    /* 0x9A */ s16 unk9A;
    char pad9C[2];
    /* 0x9E */ s16 unk9E;
    char padA0[4];
    /* 0xA4 */ s16 unkA4;
    char padA6[2];
    /* 0xA8 */ s16 unkA8;
    char padAA[0x36];
    /* 0xE0 */ s32 unkE0;
} Actor;

extern s32 Player_WithinXZ_80057114(s32 a, s32 b, s32 c);

void func_8013FDF0(Actor *arg0) {
    if (Player_WithinXZ_80057114(arg0->unk9A, arg0->unk9E, arg0->unkA4) != 0) {
        arg0->unk80 = 2;
        arg0->unkA8 = 0x280;
        arg0->unkE0 = arg0->unkE0 & 0xFFFEFFFF;
    }
}
