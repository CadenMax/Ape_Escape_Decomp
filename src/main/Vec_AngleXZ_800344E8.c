#include "ctx.h"

extern void func_800301D0(VECTOR *, VECTOR *);
extern s32 func_800145F0(s32, s32);

s32 Vec_AngleXZ_800344E8(VECTOR *arg0, VECTOR *arg1) {
    VECTOR sp10;
    VECTOR sp20;
    s32 dot;
    s32 cross;

    func_800301D0(arg0, &sp10);
    func_800301D0(arg1, &sp20);
    dot = ((sp10.vx * sp20.vx) + (sp10.vz * sp20.vz)) >> 12;
    cross = ((sp10.vx * sp20.vz) - (sp10.vz * sp20.vx)) / 4096;
    return func_800145F0(cross, dot);
}
