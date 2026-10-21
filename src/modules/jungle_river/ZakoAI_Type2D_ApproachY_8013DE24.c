#include "ctx.h"
#include "zako.h"

extern int abs(int);

void ZakoAI_Type2D_ApproachY_8013DE24(Zako *z, s16 targetY, s16 maxSpeed) {
    s32 diff;
    s32 magnitude;

    targetY -= (u16)z->posY;
    diff = targetY;
    magnitude = abs(diff);
    if (maxSpeed < magnitude) {
        z->velY = maxSpeed;

        if (diff <= 0) {
            z->velY = -maxSpeed;
        }
    } else {
        z->velY = targetY;
    }
}
