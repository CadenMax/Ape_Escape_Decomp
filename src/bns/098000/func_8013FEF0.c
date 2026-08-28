#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x6A];
    s16 unk9A;
    s16 unk9C;
    s16 unk9E;
    char unkA0[0x40];
    s32 unkE0;
} Entity;

extern Entity *D_80140D4C;

void func_8013FEF0(Entity *arg0) {
    s32 h1;
    s32 x;
    s32 z;
    s32 dz;
    Entity *o;

    h1 = arg0->unk9A;
    x = arg0->unk24;
    o = D_80140D4C;
    z = arg0->unk2C;
    dz = arg0->unk9E - z;
    arg0->unkE0 = (arg0->unkE0 & 0xFFF7FFFF) |
        ((u32) (((h1 - x) * (o->unk2C - z)) - ((o->unk24 - x) * dz)) >> 0x1F) << 0x13;
}
