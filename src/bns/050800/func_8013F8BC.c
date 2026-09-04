#include "ctx.h"

typedef struct Entity {
    char unk00[0x28];
    s32 unk28;
    char unk2C[0x9A - 0x2C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char unkA0[0xA6 - 0xA0];
    s16 unkA6;
} Entity;

extern s32 D_800EC2C8;
extern s32 D_801422E0;

extern s32 func_8005656C(Entity *, s32, s32, s32, s32);

s32 func_8013F8BC(Entity *arg0) {
    s32 var_v0;

    var_v0 = 0;
    if (func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA6) == 0) {
        var_v0 = (D_800EC2C8 < D_801422E0) ^ 1;
    }
    return var_v0;
}
