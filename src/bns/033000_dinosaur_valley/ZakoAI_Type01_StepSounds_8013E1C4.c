#include "ctx.h"
#include "zako.h"

extern void ZakoAI_Type01_PlayStepSE_8013E174(Zako *arg0, s32 arg1, s32 arg2);

void ZakoAI_Type01_StepSounds_8013E1C4(Zako *z) {
    switch (z->anim) {
    case 0:
        ZakoAI_Type01_PlayStepSE_8013E174(z, 0x10, 0x2E);
        break;
    case 1:
        ZakoAI_Type01_PlayStepSE_8013E174(z, 5, 0x12);
        break;
    }
}
