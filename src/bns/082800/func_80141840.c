#include "ctx.h"

typedef struct Entity {
    char pad0[0x28];
    s32 unk28;
    char pad2C[0x9A - 0x2C];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char padA0[0xA6 - 0xA0];
    s16 unkA6;
} Entity;

extern s32 D_800EC2C8;
extern s32 D_80144850;

extern s32 func_80056694(Entity *, s32, s32);
extern s32 func_8005656C(Entity *, s32, s32, s32, s32);

s32 func_80141840(Entity *arg0, s32 arg1) {
    u32 var_s0;
    u32 temp_s1;
    u8 temp_s2;

    temp_s1 = (D_800EC2C8 < D_80144850) ^ 1;
    temp_s2 = temp_s1;
    if (arg1 != 0) {
        var_s0 = 0;
        if (func_80056694(arg0, 0x5A, 0xB50) != 0) {
            var_s0 = var_s0 < temp_s1;
        }
        return var_s0;
    }
    var_s0 = 0;
    if (func_8005656C(arg0, arg0->unk9A, arg0->unk28, arg0->unk9E, arg0->unkA6) == 0) {
        var_s0 = var_s0 < temp_s2;
    }
    return var_s0;
}
