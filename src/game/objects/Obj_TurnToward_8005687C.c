#include "ctx.h"
#include "zako.h"

extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern int abs(int);

// Sets up a turn of object `z` (heading +0xAC) toward direction (dx, dz) plus
// `offset`, the short way round: turnStep (+0xB2) = signed step of at most
// maxStep, turnLeft (+0xAE) = angle difference / step. Leaves the heading unchanged.
void Obj_TurnToward_8005687C(Zako *z, s16 dx, s16 dz, s16 offset, s16 maxStep) {
    s32 diff;
    s32 sign;
    s32 mag;
    s32 step;

    diff = ((Math_AngleXZ_80046360(dx, dz) + offset + 0x2000) % 0x1000) - z->heading;
    if (diff != 0) {
        sign = -1;

        if (diff > 0) {
            sign = 1;
        }

        mag = abs(diff);
        if (mag > 0x800) {
            mag = 0x1000 - mag;
            sign = -sign;
        }

        step = mag;

        if (mag >= maxStep) {
            step = maxStep;
        }

        z->turnStep = sign * step;
        z->turnLeft = mag / step;
    }
}
