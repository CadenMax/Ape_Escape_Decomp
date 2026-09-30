#include "ctx.h"
#include "zako.h"

extern s16 D_800E7860[];

void ZakoAI_Type29_SetRidePoint_8013D3D0(Zako *arg0) {
    D_800E7860[5] = arg0->rootTrans[1] - 0xAA;
    D_800E7860[4] = arg0->posX;
    D_800E7860[6] = arg0->posZ;
}
