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

s32 TVTower_Boss_NearTarget_80140794(Entity *self, s32 radius) {
    s32 dx;
    s32 dy;
    s32 dz;

    dx = self->unk88 - self->unk24;
    dy = self->unk8A - self->unk28;
    dz = self->unk8C - self->unk2C;
    return ((dx * dx) + (dy * dy) + (dz * dz)) < (radius * radius);
}
