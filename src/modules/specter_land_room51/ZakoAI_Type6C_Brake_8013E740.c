#include "ctx.h"
#include "zako.h"

void ZakoAI_Type6C_Brake_8013E740(Zako *z) {
    s32 speed;

    z->unkA8 -= 0x46;
    if (z->unkA8 < 0) {
        z->unkA8 = 0;
    }

    speed = z->unkA8 >> 3;
    z->posX += (z->velX * speed) >> 12;
    z->homeY += (z->velY * speed) >> 12;
    z->posZ += (z->velZ * speed) >> 12;
}
