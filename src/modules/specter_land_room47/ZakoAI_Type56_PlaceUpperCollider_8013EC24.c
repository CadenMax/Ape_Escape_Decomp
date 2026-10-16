#include "ctx.h"
#include "zako.h"
#include "collision.h"

extern CollisionShape D_80140D00_upperCollider;
extern SVECTOR D_80140D38_upperTarget;

void ZakoAI_Type56_PlaceUpperCollider_8013EC24(Zako *self) {
    s32 z;
    D_80140D00_upperCollider.x = self->posX;
    D_80140D00_upperCollider.y = self->posY - 0x1A4;
    z = self->posZ;
    D_80140D38_upperTarget.vx = D_80140D00_upperCollider.x;
    D_80140D00_upperCollider.z = z;
    D_80140D38_upperTarget.vy = D_80140D00_upperCollider.y - 0xB4;
    D_80140D38_upperTarget.vz = D_80140D00_upperCollider.z;
}
