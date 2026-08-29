#include "ctx.h"

typedef struct Entity {
    char unk0[0x24];
    s32 unk24;
    char unk28[0x4];
    s32 unk2C;
    char unk30[0x6A];
    s16 unk9A;
    char unk9C[0x2];
    s16 unk9E;
} Entity;

s32 func_8013D240(Entity *arg0) {
    s32 dx;
    s32 dz;

    dx = arg0->unk9A - arg0->unk24;
    dz = arg0->unk9E - arg0->unk2C;
    return ((dx * dx) + (dz * dz)) < 0x121;
}
