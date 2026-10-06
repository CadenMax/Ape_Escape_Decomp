#include "ctx.h"
#include "zako.h"

extern s32 D_80141408_type20StackSpin;
extern s16 func_8002FC40(s16);
extern s16 func_8002FB70(s16);

void ZakoAI_Type1A_SetHeading_8013E22C(Zako *self, Zako *base) {
    s32 angle;

    if (((u32) self->flags.w >> 0x13) & 1) {
        angle = base->heading + D_80141408_type20StackSpin;
    } else {
        angle = base->heading + 0x1000 - D_80141408_type20StackSpin;
    }
    // volatile: forces heading to be re-read from memory for the sin/cos calls; needed for the byte match
    *(volatile s16 *)&self->heading = angle % 0x1000;
    self->dir.vx = func_8002FC40(self->heading);
    self->dir.vz = func_8002FB70(self->heading);
}
