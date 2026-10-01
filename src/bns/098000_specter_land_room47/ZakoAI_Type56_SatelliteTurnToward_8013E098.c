#include "ctx.h"
#include "amusec1boss.h"

extern s32 Math_AngleXZ_80046360(s32, s32);
extern s32 func_8002FC40(s32);
extern s32 func_8002FB70(s32);
extern s32 abs(s32);

void ZakoAI_Type56_SatelliteTurnToward_8013E098(Type56Satellite *sat, s16 dx, s16 dz) {
    s32 angle;
    s32 delta;
    s32 magnitude;
    s32 direction;
    s32 step;
    s32 base;
    s32 target;

    angle = Math_AngleXZ_80046360(sat->dir.vx, sat->dir.vz);
    target = Math_AngleXZ_80046360(dx, dz);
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
        sat->dir.vx = func_8002FC40(angle);
        sat->dir.vz = func_8002FB70(angle);
    }
}
