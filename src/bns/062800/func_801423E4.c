#include "ctx.h"

typedef struct EntityA {
    u8 unk00[0x28];
    s32 unk28;
    u8 unk2C[0x9A - 0x2C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    u8 unkA0[4];
    s16 unkA4;
} EntityA;

extern s32 func_8005656C(EntityA *, s16, s32, s16, s32);

s32 func_801423E4(EntityA *arg0) {
    return func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, (s32) arg0->unkA4) == 0;
}
