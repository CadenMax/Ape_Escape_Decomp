#include "ctx.h"

extern s32 ZakoAI_Type25_ClampMag_8013E43C(s32, s32);

void ZakoAI_Type25_Accelerate_8013E46C(s16 *vel, s16 *out, s32 delta, s32 maxVel, s32 step) {
    s16 v;

    *vel = v = *vel + ZakoAI_Type25_ClampMag_8013E43C(delta, step);
    if (v > maxVel) {
        *vel = maxVel;
    } else if (v < -maxVel) {
        *vel = -maxVel;
    }

    *out = *vel;

    if (*vel < 0) {
        *vel = *vel + 1;
    } else if (*vel > 0) {
        *vel = *vel - 1;
    }
}
