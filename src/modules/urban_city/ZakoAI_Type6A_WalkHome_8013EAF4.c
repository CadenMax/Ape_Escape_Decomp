#include "ctx.h"
#include "zako.h"

extern s32 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_WalkToXZ_80055AC0(Zako *, s16, s16, s16);
extern void ZakoAI_Type6A_StepSE_8013EA38(Zako *);
extern s32 ZakoAI_Type6A_IsAtHome_8013EABC(Zako *);

void ZakoAI_Type6A_WalkHome_8013EAF4(Zako *z) {
    Zako_WalkToXZ_80055AC0(z, z->homeX, z->homeZ, (s16)Zako_AnimPhaseWave_80056030(z, 0x3C, 0, 0));
    ZakoAI_Type6A_StepSE_8013EA38(z);

    if (ZakoAI_Type6A_IsAtHome_8013EABC(z) != 0) {
        z->state = 0xA;
    }
}
