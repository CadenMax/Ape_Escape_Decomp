#include "ctx.h"
#include "zako.h"

extern void func_80030200(s16 *, s16 *);

s32 Zako_IsInViewCone_800565E4(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s32 arg4) {
    s16 sp10[3];
    s32 temp;

    arg0->viewAngle = (arg1 << 12) / 360;
    sp10[0] = arg3;
    sp10[1] = 0;
    sp10[2] = arg4;
    func_80030200(sp10, sp10);
    temp = (sp10[0] * arg0->dir.vx) + (sp10[2] * arg0->dir.vz);
    return arg2 < (temp / 0x1000);
}
