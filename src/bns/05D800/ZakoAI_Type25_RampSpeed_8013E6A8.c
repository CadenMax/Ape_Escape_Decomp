#include "ctx.h"

void ZakoAI_Type25_RampSpeed_8013E6A8(s16 *speed, s32 maxSpeed, s32 accel) {
    if (accel != 0) {
        if (*speed < maxSpeed * 8) {
            *speed += 10;
        }
    } else {
        *speed -= 5;
        if (*speed < 0) {
            *speed = 0;
        }
    }
}
