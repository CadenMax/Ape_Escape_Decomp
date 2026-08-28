#include "ctx.h"

typedef struct Entity {
    char unk00[0x28];
    s32 unk28;
    char unk2C[0x9A - 0x2C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    s16 unkA0;
    s16 unkA2;
    s16 unkA4;
} Entity;

extern s32 D_800EC2C8;
extern s32 func_8005656C(Entity *, s32, s32, s32, s32);

s32 func_8013E888(Entity *arg0) {
    if ((func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA4) == 0) && ((arg0->unk28 - 0x12C) < D_800EC2C8)) {
        return 1;
    }
    return 0;
}
