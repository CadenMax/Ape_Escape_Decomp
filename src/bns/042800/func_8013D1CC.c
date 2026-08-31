#include "ctx.h"

typedef struct Actor {
    char unk00[0x28];
    s32 unk28;
    char unk2C[0x9A - 0x2C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
} Actor;

extern s32 func_8005656C(Actor *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 func_8013D1CC(Actor *arg0) {
    return func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA4) == 0;
}
