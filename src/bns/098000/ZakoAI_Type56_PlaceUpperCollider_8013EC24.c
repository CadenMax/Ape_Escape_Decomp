#include "ctx.h"
#include "zako.h"

extern VECTOR D_80140D00;
extern SVECTOR D_80140D38;

void ZakoAI_Type56_PlaceUpperCollider_8013EC24(Zako *arg0) {
    s32 z;
    D_80140D00.vx = arg0->posX;
    D_80140D00.vy = arg0->posY - 0x1A4;
    z = arg0->posZ;
    D_80140D38.vx = D_80140D00.vx;
    D_80140D00.vz = z;
    D_80140D38.vy = D_80140D00.vy - 0xB4;
    D_80140D38.vz = D_80140D00.vz;
}
