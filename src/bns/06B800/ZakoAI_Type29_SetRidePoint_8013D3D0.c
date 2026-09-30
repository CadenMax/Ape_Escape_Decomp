#include "ctx.h"
#include "zako.h"

extern s16 D_800E7860_zakoGen[];

void ZakoAI_Type29_SetRidePoint_8013D3D0(Zako *z) {
    D_800E7860_zakoGen[5] = z->rootTrans[1] - 0xAA;
    D_800E7860_zakoGen[4] = z->posX;
    D_800E7860_zakoGen[6] = z->posZ;
}
