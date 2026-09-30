#include "ctx.h"
#include "zako.h"

typedef struct Sub8013EBD4 {
    char pad0[0xC];
    u16 unkC;
} Sub8013EBD4;

extern s32 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_ChasePlayer_80055C20(Zako *, s16);
extern void ZakoAI_Type6A_StepSE_8013EA38(Zako *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type6A_ToIdle_8013E980(Zako *);

void ZakoAI_Type6A_Chase_8013EBD4(Zako *arg0) {
    if (arg0->anim == 2) {
        Zako_ChasePlayer_80055C20(arg0, (s16) Zako_AnimPhaseWave_80056030(arg0, 0x3C, 0, 0));
        ZakoAI_Type6A_StepSE_8013EA38(arg0);
    }
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg0->posX, arg0->posY, arg0->posZ, 0x200) == 0) {
        arg0->state = 3;
        arg0->anim = 3;
        arg0->animFrame = ((Sub8013EBD4 *)arg0->animTable)->unkC + 0x23;
    }
    if (!(arg0->flags.w & 1)) {
        ZakoAI_Type6A_ToIdle_8013E980(arg0);
    }
}
