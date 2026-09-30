#include "ctx.h"
#include "zako.h"

extern s32 func_8005656C(Zako *, s16, s32, s16, s32);

s32 func_801423E4(Zako *arg0) {
    return func_8005656C(arg0, arg0->homeX, arg0->posY, arg0->homeZ, (s32) arg0->unkA4) == 0;
}
