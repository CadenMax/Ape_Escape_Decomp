#include "ctx.h"
#include "zako.h"

extern s32 ZakoAI_Type3C_MoveSpeed_8013E308(void);
extern void Zako_MoveTowardPlayer_800555F8(Zako *, s32);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type3C_StartAttack_8013E4C4(Zako *, s32);
extern void Obj_ApplyVelocity_80055510(Zako *);
extern void ZakoAI_Type3C_StepSE_8013E654(Zako *, s32, s32);

void ZakoAI_Type3C_Approach_8013E814(Zako *arg0) {
    Zako_MoveTowardPlayer_800555F8(arg0, ZakoAI_Type3C_MoveSpeed_8013E308());
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, 0x2BC) == 0) {
        ZakoAI_Type3C_StartAttack_8013E4C4(arg0, 0xB);
    }
    Obj_ApplyVelocity_80055510(arg0);
    ZakoAI_Type3C_StepSE_8013E654(arg0, 0, 0x12);
}
