#include "ctx.h"

typedef struct Entity {
    char unk00[0x24];
    s32 unk24;
    s32 unk28;
    s32 unk2C;
    char unk30[0x58];
    s16 unk88;
    s16 unk8A;
    s16 unk8C;
} Entity;

s32 TVTower_Boss_NearTarget_80140794(Entity *arg0, s32 arg1) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = arg0->unk88 - arg0->unk24;
    dy = arg0->unk8A - arg0->unk28;
    dz = arg0->unk8C - arg0->unk2C;
    return ((dx * dx) + (dy * dy) + (dz * dz)) < (arg1 * arg1);
}
