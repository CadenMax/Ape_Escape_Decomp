#include "ctx.h"
#include "zako.h"

extern s32 func_80056E9C(s32 x, s32 y, s32 z);

void func_8013EABC(Zako *e) {
    func_80056E9C(e->posX - e->homeX, e->posZ - e->homeZ, 0x32);
}
