#include "ctx.h"
typedef struct { u8 pad0[0x50]; u8 motor; } T50; // PadSetAct actuator byte
typedef struct { u8 pad0[0x54]; s32 motorTimer; } T54; // frames left for that motor
void Banana_PadSetMotor_80101844(u8 *base, s32 a, s32 b, u8 val, s32 w, u8 force) {
    u8 *q;
    if (force || val >= ((T50 *)(b + (a * 2 + base)))->motor) {
        ((T50 *)(b + (a * 2 + base)))->motor = val;
        q = (u8 *)(a * 8 + (s32)base) + (b << 2);
        ((T54 *)q)->motorTimer = w;
    }
}
