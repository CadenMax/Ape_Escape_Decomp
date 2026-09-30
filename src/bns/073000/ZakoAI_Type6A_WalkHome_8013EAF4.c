#include "ctx.h"
#include "zako.h"

extern s32 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s16);
extern void ZakoAI_Type6A_StepSE_8013EA38(Zako *);
extern s32 ZakoAI_Type6A_IsAtHome_8013EABC(Zako *);

void ZakoAI_Type6A_WalkHome_8013EAF4(Zako *arg0) {
    Zako_WalkToXZ_80055AC0(arg0, arg0->homeX, arg0->homeZ, (s16)Zako_AnimPhaseWave_80056030(arg0, 0x3C, 0, 0));
    ZakoAI_Type6A_StepSE_8013EA38(arg0);
    if (ZakoAI_Type6A_IsAtHome_8013EABC(arg0) != 0) {
        arg0->state = 0xA;
    }
}
