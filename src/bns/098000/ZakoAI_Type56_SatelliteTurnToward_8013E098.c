#include "ctx.h"

typedef struct {
    u8 pad0[0x60];
    s16 unk60;
    u8 pad62[2];
    s16 unk64;
} Actor;

extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 abs(s32);

void ZakoAI_Type56_SatelliteTurnToward_8013E098(Actor *arg0, s16 arg1, s16 arg2) {
    s32 angle;
    s32 delta;
    s32 magnitude;
    s32 direction;
    s32 step;
    s32 base;
    s32 target;

    angle = Math_AngleXZ_80046360(arg0->unk60, arg0->unk64);
    target = Math_AngleXZ_80046360(arg1, arg2);
    base = angle - 0x3000;
    delta = (target - base) % 0x1000;
    if (delta != 0) {
        direction = delta > 0 ? 1 : -1;
        magnitude = abs(delta);
        if (magnitude > 0x800) {
            magnitude = 0x1000 - magnitude;
            direction = -direction;
        }
        step = 0x5B;
        if (magnitude < step) {
            step = magnitude;
        }
        step = angle + direction * step + 0x1000;
        angle = step % 0x1000;
        arg0->unk60 = func_8002FC40(angle);
        arg0->unk64 = func_8002FB70(angle);
    }
}
