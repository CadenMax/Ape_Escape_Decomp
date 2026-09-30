#include "ctx.h"
#include "zako.h"

extern int abs(int);

s32 Zako_ReturnToHomeY_80055BBC(Zako *arg0, s16 arg1) {
    s32 diff;
    s32 magnitude;

    diff = (s16)(arg0->posY - arg0->homeY);
    magnitude = abs(diff);
    if (arg1 >= magnitude) {
        arg0->velY = 0;
        arg0->posY = arg0->homeY;
        return 1;
    }
    if (diff > 0) {
        arg0->velY = -arg1;
    } else {
        arg0->velY = arg1;
    }
    return 0;
}
