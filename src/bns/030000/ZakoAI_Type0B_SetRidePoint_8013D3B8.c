#include "ctx.h"
#include "zako.h"

extern ZakoGen D_800E7860_zakoGen;

void ZakoAI_Type0B_SetRidePoint_8013D3B8(Zako *z) {
    D_800E7860_zakoGen.rideY = z->rootTrans[1] - 0xB4;
    D_800E7860_zakoGen.rideX = z->posX + (-(z->dir.vx * 150) >> 12);
    D_800E7860_zakoGen.rideZ = z->posZ + (-(z->dir.vz * 150) >> 12);
}
