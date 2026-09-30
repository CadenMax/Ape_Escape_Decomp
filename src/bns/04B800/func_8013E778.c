#include "ctx.h"
#include "zako.h"

extern s32 func_8013E70C(Zako *);
extern s32 func_8013E73C(Zako *);

void func_8013E778(Zako *arg0) {
    if ((func_8013E70C(arg0) == 0) && (func_8013E73C(arg0) != 0)) {
        arg0->velZ = 0;
        arg0->velX = 0;
        arg0->posX = arg0->homeX;
        arg0->posZ = arg0->homeZ;
    }
}
