#include "ctx.h"
#include "banana.h"

s32 Banana_DancerArmRotStep_801045F0(BananaDancer *self, s32 arm, s16 step) {
    s16 cur;
    s16 count;

    count = 0;
    cur = self->arm[arm].u.turn.ang;
    do {
        count += step;
        cur += step;

        if (step >= 0) {
            if (cur >= 0x800) {
                cur = -0x800;
            }
        } else {
            if (cur < -0x800) {
                cur = 0x600;
            }
        }
    } while (cur != self->arm[arm].u.turn.ang0);

    return count / self->arm[arm].count;
}
