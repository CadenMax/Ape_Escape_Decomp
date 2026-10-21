#include "ctx.h"
#include "zako.h"

// speed ramp on unkA8: with flags bit 16 add accel up to maxSpeed*8 then clear the bit; otherwise add decel and on <= 0 set the bit and return 1
s32 Zako_StepSpeedRamp_80056DE4(Zako *z, s16 maxSpeed, s32 accel, s32 decel) {
    if (!((z->flags.w >> 16) & 1)) {
        z->unkA8 += decel;
        if (z->unkA8 <= 0) {
            z->flags.w |= 0x10000;
            return 1;
        }
    } else {
        z->unkA8 += accel;
        if (z->unkA8 > maxSpeed * 8) {
            z->unkA8 = maxSpeed << 3;
            z->flags.w &= ~0x10000;
        }
    }

    return 0;
}
