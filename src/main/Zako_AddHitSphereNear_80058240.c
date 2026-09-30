#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRange_8005656C(Zako *, s32, s32, s32, s32);
extern s32 Zako_AddHitSphere_8005815C(Zako *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6);

s32 Zako_AddHitSphereNear_80058240(Zako *arg0, s16 arg1, s16 arg2, s16 arg3, s16 arg4, s16 arg5, s16 arg6) {
    if (Zako_IsPlayerOutOfRange_8005656C(arg0, arg2, arg3, arg4, (s16)(arg1 + 0x200)) != 0) {
        return 0;
    }
    return Zako_AddHitSphere_8005815C(arg0, arg1, arg2, arg3, arg4, arg5, arg6);
}
