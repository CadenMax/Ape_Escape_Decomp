#include "ctx.h"
#include "zako.h"

extern s32 func_8005830C(Zako *, s32);
extern s32 func_80058240(Zako *, s32, s32, s32, s32, s32, s32);
extern VECTOR D_80141168;

void func_8013E214(Zako *arg0) {
    if (func_8005830C(arg0, 0) == 6) {
        arg0->countdown = 0;
        return;
    }
    arg0->hit[0] = func_80058240(arg0, 0x12C, (s16) D_80141168.vx, (s16) D_80141168.vy, (s16) D_80141168.vz, 1, 0x203);
}
