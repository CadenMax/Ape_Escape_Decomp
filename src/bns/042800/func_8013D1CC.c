#include "ctx.h"
#include "zako.h"

extern s32 func_8005656C(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4);

s32 func_8013D1CC(Zako *arg0) {
    return func_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, arg0->unkA4) == 0;
}
