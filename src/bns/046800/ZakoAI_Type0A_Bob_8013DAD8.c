#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern s32 func_8002FB70(s32);
extern void ZakoAI_Type0A_Clamp_8013D968(s32 *, s32, s32);
extern void ZakoAI_Type0A_SetHeight_8013D9A4(Zako *, s32, s32);

void ZakoAI_Type0A_Bob_8013DAD8(Zako *z) {
    s32 dy;
    s32 bob;

    dy = D_800EC2C8_playerPosY - z->posY;
    Zako_StepOrbitAngle_80055A08(z, 8);
    bob = (func_8002FB70(z->orbitAngle) * 200) >> 12;
    ZakoAI_Type0A_Clamp_8013D968(&dy, 5, -5);
    ZakoAI_Type0A_SetHeight_8013D9A4(z, dy, z->homeY + z->velY + bob);
}
