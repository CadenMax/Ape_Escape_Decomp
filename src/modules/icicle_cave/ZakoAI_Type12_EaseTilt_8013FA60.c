#include "ctx.h"

void ZakoAI_Type12_EaseTilt_8013FA60(s16 *tilt, s32 limit) {
    if (*tilt > 0) {
        *tilt -= 5;
        if (*tilt > limit) {
            *tilt = limit;
        }
    } else if (*tilt < 0) {
        *tilt += 5;
        if (*tilt < -limit) {
            *tilt = -limit;
        }
    }
}
