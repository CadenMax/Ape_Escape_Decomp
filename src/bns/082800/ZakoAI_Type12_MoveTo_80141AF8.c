#include "ctx.h"
#include "zako.h"

extern void Zako_StepSpeedRamp_80056DE4(void *, s32, s32, s32);
extern void Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type12_MoveTo_80141AF8(Zako *arg0, s16 arg1, s16 arg2, s16 arg3) {
    if (arg0->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(arg0, 0x1E, 0x14, 0);
    }
    Zako_MoveToPoint_80055738(arg0, arg1, arg2, arg3, (s32) ((u16)arg0->unkA8 << 0x10) >> 0x13);
    Zako_TurnToPlayer_8005698C(arg0);
    if (Zako_IsOutsideArea_80055390(arg0, 0) == 0) {
        Obj_ApplyVelocity_80055510(arg0);
    }
}
