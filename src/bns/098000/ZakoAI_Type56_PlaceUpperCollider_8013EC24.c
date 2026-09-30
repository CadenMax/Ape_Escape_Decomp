#include "ctx.h"
#include "zako.h"

extern VECTOR D_80140D00_upperCollider;
extern SVECTOR D_80140D38_upperTarget;

void ZakoAI_Type56_PlaceUpperCollider_8013EC24(Zako *self) {
    s32 z;
    D_80140D00_upperCollider.vx = self->posX;
    D_80140D00_upperCollider.vy = self->posY - 0x1A4;
    z = self->posZ;
    D_80140D38_upperTarget.vx = D_80140D00_upperCollider.vx;
    D_80140D00_upperCollider.vz = z;
    D_80140D38_upperTarget.vy = D_80140D00_upperCollider.vy - 0xB4;
    D_80140D38_upperTarget.vz = D_80140D00_upperCollider.vz;
}
