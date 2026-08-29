#include "ctx.h"

typedef struct EntityB {
    char pad0[0x24];
    s32 unk24;
    char pad28[0x2C - 0x28];
    s32 unk2C;
    char pad30[0x9A - 0x30];
    s16 unk9A;
    char pad9C[0x9E - 0x9C];
    s16 unk9E;
} EntityB;

s32 func_8013E73C(EntityB *arg0) {
    s32 dx;
    s32 dz;

    dx = arg0->unk9A - arg0->unk24;
    dz = arg0->unk9E - arg0->unk2C;
    return ((dx * dx) + (dz * dz)) < 0x121;
}
