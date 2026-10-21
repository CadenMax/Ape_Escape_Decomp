#include "ctx.h"
#include "zako.h"

typedef struct Sub8013EBD4 {
    char pad0[0xC];
    u16 anim3Start;                     // animTable[3].start
} Sub8013EBD4;

extern s32 Zako_AnimPhaseWave_80056030(Zako *, s32, s32, s32);
extern void Zako_ChasePlayer_80055C20(Zako *, s16);
extern void ZakoAI_Type6A_StepSE_8013EA38(Zako *);
extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern void ZakoAI_Type6A_ToIdle_8013E980(Zako *);

void ZakoAI_Type6A_Chase_8013EBD4(Zako *z) {
    if (z->anim == 2) {
        Zako_ChasePlayer_80055C20(z, (s16) Zako_AnimPhaseWave_80056030(z, 0x3C, 0, 0));
        ZakoAI_Type6A_StepSE_8013EA38(z);
    }

    if (Zako_IsPlayerOutOfRange_8005656C(z, z->posX, z->posY, z->posZ, 0x200) == 0) {
        z->state = 3;
        z->anim = 3;
        z->animFrame = ((Sub8013EBD4 *)z->animTable)->anim3Start + 0x23;
    }

    if (!(z->flags.w & 1)) {
        ZakoAI_Type6A_ToIdle_8013E980(z);
    }
}
