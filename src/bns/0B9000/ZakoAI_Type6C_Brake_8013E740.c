#include "ctx.h"
#include "zako.h"

void ZakoAI_Type6C_Brake_8013E740(Zako *arg0) {
    s32 temp;

    arg0->unkA8 -= 0x46;
    if (arg0->unkA8 < 0) {
        arg0->unkA8 = 0;
    }
    temp = arg0->unkA8 >> 3;
    arg0->posX += (arg0->velX * temp) >> 12;
    arg0->homeY += (arg0->velY * temp) >> 12;
    arg0->posZ += (arg0->velZ * temp) >> 12;
}
