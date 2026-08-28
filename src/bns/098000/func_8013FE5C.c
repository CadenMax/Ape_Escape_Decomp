#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
} Entity;

extern Entity *D_80140D4C;

s32 func_8013FE5C(Entity *arg0, s32 arg1) {
    s32 dx;
    s32 dz;
    s32 r;

    dx = arg0->unk24 - D_80140D4C->unk24;
    dz = arg0->unk2C - D_80140D4C->unk2C;
    r = arg1 + 0x800;
    return ((dx * dx) + (dz * dz)) < (r * r);
}
