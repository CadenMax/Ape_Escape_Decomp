#include "ctx.h"

typedef struct {
    char pad0[0x24];
    s32 unk24;
    char pad28[4];
    s32 unk2C;
    char pad30[0x64];
    s16 unk94;
    char pad96[2];
    s16 unk98;
    s16 unk9A;
    char pad9C[2];
    s16 unk9E;
    char padA0[6];
    s16 unkA6;
} Obj;

s32 func_80055390(Obj *arg0, s16 arg1) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = arg0->unk9A - (arg0->unk24 + arg0->unk94);
    dz = arg0->unk9E - (arg0->unk2C + arg0->unk98);
    r = arg0->unkA6 + arg1;
    return (r * r) < (dx * dx) + (dz * dz);
}
