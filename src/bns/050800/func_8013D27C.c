#include "ctx.h"
#include "zako.h"

extern s32 func_8013D210(Zako *);
extern s32 func_8013D240(Zako *);

void func_8013D27C(Zako *arg0) {
    if ((func_8013D210(arg0) == 0) && (func_8013D240(arg0) != 0)) {
        arg0->velZ = 0;
        arg0->velX = 0;
        arg0->posX = arg0->homeX;
        arg0->posZ = arg0->homeZ;
    }
}
