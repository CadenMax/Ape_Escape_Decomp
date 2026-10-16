#include "ctx.h"
#include "zako.h"

extern void Obj_TurnToward_8005687C(Zako *, s32, s32, s32, s32);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern void ZakoAI_Type3E_SetVelY_801405F8(Zako *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type3E_ReturnHome_801406D8(Zako *e) {
    Obj_TurnToward_8005687C(e, (s16)(e->homeX - e->posX), (s16)(e->homeZ - e->posZ), 0, e->turnSpeed);
    Zako_SetForwardVel_80056220(e, 0x12);
    ZakoAI_Type3E_SetVelY_801405F8(e, (e->homeY - e->posY) >> 2, 0x14);
    Obj_ApplyVelocity_80055510(e);
}
