#include "ctx.h"
#include "zako.h"

extern s32 D_80141408_type20StackSpin;
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type1A_SetHeading_8013E22C(Zako *self, Zako *base) {
    s32 var_v0;
    s32 angle;
    s32 spin;

    if (((u32) self->flags.w >> 0x13) & 1) {
        angle = base->heading + D_80141408_type20StackSpin;
    } else {
        spin = D_80141408_type20StackSpin;
        spin -= 0x1000;
        angle = base->heading - spin;
    }
    var_v0 = angle;
    if (angle < 0) {
        var_v0 = angle + 0xFFF;
    }
    *(volatile s16 *)&self->heading = (s16)(angle - ((var_v0 >> 0xC) << 0xC));
    self->dir.vx = func_8002FC40(self->heading);
    self->dir.vz = func_8002FB70(self->heading);
}
