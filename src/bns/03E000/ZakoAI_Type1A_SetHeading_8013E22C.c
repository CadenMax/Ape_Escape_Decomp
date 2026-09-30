#include "ctx.h"
#include "zako.h"

extern s32 D_80141408_type20StackSpin;
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type1A_SetHeading_8013E22C(Zako *arg0, Zako *arg1) {
    s32 var_v0;
    s32 var_v1;
    s32 temp;

    if (((u32) arg0->flags.w >> 0x13) & 1) {
        var_v1 = arg1->heading + D_80141408_type20StackSpin;
    } else {
        temp = D_80141408_type20StackSpin;
        temp -= 0x1000;
        var_v1 = arg1->heading - temp;
    }
    var_v0 = var_v1;
    if (var_v1 < 0) {
        var_v0 = var_v1 + 0xFFF;
    }
    *(volatile s16 *)&arg0->heading = (s16)(var_v1 - ((var_v0 >> 0xC) << 0xC));
    arg0->dir.vx = func_8002FC40(arg0->heading);
    arg0->dir.vz = func_8002FB70(arg0->heading);
}
