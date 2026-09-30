#include "ctx.h"

extern s32 Zako_PopHitResult_8005830C(s32, s32);

s32 ZakoAI_Type3C_SwordHitResult_8013E334(s32 arg0) {
    if (Zako_PopHitResult_8005830C(arg0, 0) == 6 || Zako_PopHitResult_8005830C(arg0, 1) == 6) {
        return 1;
    }
    return 0;
}
