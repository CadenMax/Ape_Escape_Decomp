#include "ctx.h"

extern void func_800301D0(VECTOR *, VECTOR *);

s16 Vec_DotXZL_80034960(VECTOR *arg0, VECTOR *arg1) {
    VECTOR sp10;
    VECTOR sp20;

    func_800301D0(arg0, &sp10);
    func_800301D0(arg1, &sp20);
    return ((sp10.vx * sp20.vx) + (sp10.vz * sp20.vz)) / 4096;
}
