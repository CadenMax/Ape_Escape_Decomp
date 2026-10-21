#include "ctx.h"
#include "zako.h"

extern int abs(int);

s32 Zako_ReturnToHomeY_80055BBC(Zako *z, s16 speed) {
    s32 diff;
    s32 magnitude;

    diff = (s16)(z->posY - z->homeY);
    magnitude = abs(diff);
    if (speed >= magnitude) {
        z->velY = 0;
        z->posY = z->homeY;
        return 1;
    }

    if (diff > 0) {
        z->velY = -speed;
    } else {
        z->velY = speed;
    }

    return 0;
}
