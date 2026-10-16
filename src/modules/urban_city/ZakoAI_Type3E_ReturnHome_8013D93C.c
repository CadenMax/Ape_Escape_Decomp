#include "ctx.h"
#include "zako.h"

extern void Obj_TurnToward_8005687C(Zako *, s16, s16, s32, s32);
extern void Zako_SetForwardVel_80056220(Zako *, s32);
extern void ZakoAI_Type3E_SetVelY_8013D85C(Zako *, s32, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);

void ZakoAI_Type3E_ReturnHome_8013D93C(Zako *z) {
    Obj_TurnToward_8005687C(z, (s16)(z->homeX - z->posX), (s16)(z->homeZ - z->posZ), 0, z->turnSpeed);
    Zako_SetForwardVel_80056220(z, 0x12);
    ZakoAI_Type3E_SetVelY_8013D85C(z, (z->homeY - z->posY) >> 2, 0x14);
    Obj_ApplyVelocity_80055510(z);
}
