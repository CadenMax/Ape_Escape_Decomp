#include "ctx.h"
#include "zako.h"

extern s32 func_80055AC0(Zako *arg0, s32 arg1, s32 arg2, s32 arg3);
extern s16 func_80056364(Zako *arg0, s32 arg1);

void func_80052D90(Zako *arg0) {
    s32 dx;
    s32 dy;

    func_80055AC0(arg0, arg0->homeX, arg0->homeZ, 8);
    func_80056364(arg0, 0x40);
    dx = arg0->homeX - arg0->posX;
    dy = arg0->homeZ - arg0->posZ;
    if (((dx * dx) + (dy * dy)) < 0x400) {
        arg0->state = 1;
        arg0->velZ = 0;
        arg0->velY = 0;
        arg0->velX = 0;
    }
}
