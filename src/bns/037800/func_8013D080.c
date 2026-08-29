#include "ctx.h"

typedef struct Entity {
    char pad0[0x44];
    s16 unk44;
    s16 unk46;
} Entity;

extern void func_80056E70(Entity *, s32, s32);

void func_8013D080(Entity *arg0, s16 arg1) {
    s16 var_v0;

    func_80056E70(arg0, 2, arg1);
    if (arg1 == 5) {
        arg0->unk46 = -0xA0;
        var_v0 = 0x78;
        goto block_4;
    }
    if (arg1 == 1) {
        arg0->unk46 = -0x14A;
        var_v0 = 0xA0;
block_4:
        arg0->unk44 = var_v0;
    }
}
