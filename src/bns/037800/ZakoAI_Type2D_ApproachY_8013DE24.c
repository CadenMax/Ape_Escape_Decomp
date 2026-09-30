#include "ctx.h"
#include "zako.h"

extern int abs(int);

void ZakoAI_Type2D_ApproachY_8013DE24(Zako *arg0, s16 arg1, s16 arg2) {
    s32 diff;
    s32 magnitude;

    arg1 -= (u16)arg0->posY;
    diff = arg1;
    magnitude = abs(diff);
    if (arg2 < magnitude) {
        arg0->velY = arg2;
        if (diff <= 0) {
            arg0->velY = -arg2;
        }
    } else {
        arg0->velY = arg1;
    }
}
