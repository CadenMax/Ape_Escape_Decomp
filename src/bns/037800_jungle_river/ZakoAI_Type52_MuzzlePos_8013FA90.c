#include "ctx.h"
#include "zako.h"

typedef struct Unk8013FA90B {
    s16 x;                              // muzzle x
    s16 y;                              // muzzle y
    s16 z;                              // muzzle z
} Unk8013FA90B;

void ZakoAI_Type52_MuzzlePos_8013FA90(Zako *self, Unk8013FA90B *out) {
    out->x = (u16)self->posX + ((self->dir.vx * 195) >> 9);
    out->y = (u16)self->posY - 100;
    out->z = (u16)self->posZ + ((self->dir.vz * 195) >> 9);
}
