#include "ctx.h"
#include "zako.h"

typedef struct Unk8013FA90B {
    s16 unk0;
    s16 unk2;
    s16 unk4;
} Unk8013FA90B;

void ZakoAI_Type52_MuzzlePos_8013FA90(Zako *self, Unk8013FA90B *out) {
    out->unk0 = (u16)self->posX + ((self->dir.vx * 195) >> 9);
    out->unk2 = (u16)self->posY - 100;
    out->unk4 = (u16)self->posZ + ((self->dir.vz * 195) >> 9);
}
