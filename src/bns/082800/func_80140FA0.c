#include "ctx.h"

typedef struct Entity {
    char unk00[0x28];
    s32 unk28;
    char unk2C[0x9A - 0x2C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char unkA0[0xA4 - 0xA0];
    s16 unkA4;
} Entity;

extern s32 func_8005656C(Entity *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 func_80140FA0(Entity *arg0) {
    return func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA4) == 0;
}
