#include "ctx.h"
#include "zako.h"

extern s32 D_800EC2C8_playerPosY;
extern void Zako_StepOrbitAngle_80055A08(Zako *, s32);
extern s32 func_8002FB70(s32);
extern void ZakoAI_Type0A_Clamp_8013D968(s32 *, s32, s32);
extern void func_8013D9A4(Zako *, s32, s32);

void ZakoAI_Type0A_Bob_8013DAD8(Zako *arg0) {
    s32 sp10;
    s32 temp_s0;

    sp10 = D_800EC2C8_playerPosY - arg0->posY;
    Zako_StepOrbitAngle_80055A08(arg0, 8);
    temp_s0 = (func_8002FB70(arg0->orbitAngle) * 200) >> 12;
    ZakoAI_Type0A_Clamp_8013D968(&sp10, 5, -5);
    func_8013D9A4(arg0, sp10, arg0->homeY + arg0->velY + temp_s0);
}
