#include "ctx.h"
#include "zako.h"

extern ZakoGen D_800E7860_zakoGen;

void ZakoAI_Type29_SetRidePoint_8013D3D0(Zako *z) {
    D_800E7860_zakoGen.rideY = z->rootTrans[1] - 0xAA;
    D_800E7860_zakoGen.rideX = z->posX;
    D_800E7860_zakoGen.rideZ = z->posZ;
}
