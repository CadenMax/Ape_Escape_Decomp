#include "ctx.h"
#include "zako.h"

extern void Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern void Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type12_MoveTo_8013FB54(Zako *z, s16 tx, s16 ty, s16 tz) {
    if (z->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(z, 0x1E, 0x14, 0);
    }

    Zako_MoveToPoint_80055738(z, tx, ty, tz, (s32) ((s32) ((u16)z->unkA8 << 16) >> 19));

    if (Zako_IsOutsideArea_80055390(z, 0) == 0) {
        Obj_ApplyVelocity_80055510(z);
    }
}
