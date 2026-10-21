#include "ctx.h"

extern s32 Zako_PopHitResult_8005830C(s32, s32);

// ZakoAI_Type3C_SwordHitSpheres calls this with no argument (a0 still holds z there); ZakoAI_Type3C_SwingFrame passes z
s32 ZakoAI_Type3C_SwordHitResult_8013E334(s32 z) {
    if (Zako_PopHitResult_8005830C(z, 0) == 6 || Zako_PopHitResult_8005830C(z, 1) == 6) {
        return 1;
    }

    return 0;
}
