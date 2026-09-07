#include "ctx.h"

typedef struct Vec3s {
    s16 x;
    s16 y;
    s16 z;
} Vec3s;

typedef struct Thing {
    char pad0[0x24];
    s16 unk24;
    char pad26[2];
    s16 unk28;
    char pad2A[2];
    s16 unk2C;
} Thing;

extern Vec3s D_80145D30;

void func_80140530(Thing *e) {
    D_80145D30.x = e->unk24;
    D_80145D30.y = e->unk28;
    D_80145D30.z = e->unk2C;
}
