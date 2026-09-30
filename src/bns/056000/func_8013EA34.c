#include "ctx.h"
#include "zako.h"

extern s32 func_8013E9C8(Zako *arg0);
extern s32 func_8013E9F8(Zako *arg0);

void func_8013EA34(Zako *arg0) {
    if (func_8013E9C8(arg0) == 0) {
        if (func_8013E9F8(arg0) != 0) {
            arg0->velZ = 0;
            arg0->velX = 0;
            arg0->posX = arg0->homeX;
            arg0->posZ = arg0->homeZ;
        }
    }
}
