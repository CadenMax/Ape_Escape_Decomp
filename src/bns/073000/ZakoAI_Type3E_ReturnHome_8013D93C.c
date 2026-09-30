#include "ctx.h"
#include "zako.h"

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern void ZakoAI_Type3E_SetVelY_8013D85C(Zako *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type3E_ReturnHome_8013D93C(Zako *arg0) {
    Obj_TurnToward_8005687C(arg0, (s16)(arg0->homeX - arg0->posX), (s16)(arg0->homeZ - arg0->posZ), 0, arg0->turnSpeed);
    Zako_SetForwardVel_80056220(arg0, 0x12);
    ZakoAI_Type3E_SetVelY_8013D85C(arg0, (arg0->homeY - arg0->posY) >> 2, 0x14);
    Obj_ApplyVelocity_80055510(arg0);
}
