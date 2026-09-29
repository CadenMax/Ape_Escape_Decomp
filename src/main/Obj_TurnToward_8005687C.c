#include "ctx.h"

typedef struct Struct8005687C {
    u8 pad0[0xAC];
    s16 unkAC;
    s16 unkAE;
    s16 unkB0;
    s16 unkB2;
} Struct8005687C;

extern s32 Math_AngleXZ_80046360(s32 arg0, s32 arg1);
extern int abs(int);

// Turns object `arg0` (heading +0xAC, 0..0xFFF) toward direction (arg1, arg2)
// plus offset arg3, the short way round, by a limited step.
void Obj_TurnToward_8005687C(Struct8005687C *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4) {
    s32 diff;
    s32 sign;
    s32 mag;
    s32 step;

    diff = ((Math_AngleXZ_80046360(arg1, arg2) + arg3 + 0x2000) % 0x1000) - arg0->unkAC;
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
        if (mag >= arg4) {
            step = arg4;
        }
        arg0->unkB2 = sign * step;
        arg0->unkAE = mag / step;
    }
}
