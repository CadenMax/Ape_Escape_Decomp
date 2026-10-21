#include "ctx.h"
#include "zako.h"

extern void Zako_StepSpeedRamp_80056DE4(void *, s32, s32, s32);
extern void Zako_MoveToPoint_80055738(Zako *, s16, s16, s16, s32);
extern void Zako_TurnToPlayer_8005698C(Zako *);
extern s32 Zako_IsOutsideArea_80055390(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type12_MoveTo_80141AF8(Zako *self, s16 x, s16 y, s16 z) {
    if (self->flags.h[1] & 1) {
        Zako_StepSpeedRamp_80056DE4(self, 0x1E, 0x14, 0);
    }

    Zako_MoveToPoint_80055738(self, x, y, z, (s32) ((u16)self->unkA8 << 0x10) >> 0x13);
    Zako_TurnToPlayer_8005698C(self);

    if (Zako_IsOutsideArea_80055390(self, 0) == 0) {
        Obj_ApplyVelocity_80055510(self);
    }
}
