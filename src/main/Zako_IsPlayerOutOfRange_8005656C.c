#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRangeY_8005650C(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s32, s32, s16);

s32 Zako_IsPlayerOutOfRange_8005656C(Zako *arg0, s32 arg1, s32 arg2, s32 arg3, s16 arg4) {
    s32 ret;

    ret = 0;
    if (Zako_IsPlayerOutOfRangeY_8005650C(arg0, arg2) != 0) {
        ret = 1;
    } else if (arg4 != 0) {
        if (Player_WithinXZ_80057114(arg1, arg3, arg4) == 0) {
            ret = 1;
        }
    }
    return ret;
}
