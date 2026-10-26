#include "ctx.h"
#include "banana.h"

extern void Banana_PadSetMotor_80101844(BananaPad *, s32, s32, u8, s32, s32);

void Banana_PadMotorPulse_80101818(BananaPad *a, s32 b, s32 c, u8 d) {
    Banana_PadSetMotor_80101844(a, b, c, d, 1, 0);
}
