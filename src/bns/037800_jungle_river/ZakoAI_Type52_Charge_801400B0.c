#include "ctx.h"
#include "zako.h"

extern s32 Zako_StepSpeedRamp_80056DE4(Zako *, s32, s32, s32);
extern s32 ZakoAI_Type52_PastFirstPathPoint_80140044(Zako *);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type52_Charge_801400B0(Zako *e) {
    if (Zako_StepSpeedRamp_80056DE4(e, 0x50, 0, -10) != 0 || ZakoAI_Type52_PastFirstPathPoint_80140044(e) != 0) {
        e->state = 3;
        e->orbitAngle = (u16)e->heading;
        return;
    }
    e->velX = (e->dir.vx * ((s32)(s16)e->unkA8 >> 3)) >> 12;
    e->velZ = (e->dir.vz * ((s32)(s16)e->unkA8 >> 3)) >> 12;
    Obj_ApplyVelocity_80055510(e);
}
