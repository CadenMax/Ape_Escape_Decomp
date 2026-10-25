#include "ctx.h"
#include "zako.h"

extern s32 Zako_IsPlayerOutOfRangeY_8005650C(Zako *, s32);
extern s32 Player_WithinXZ_80057114(s32 x, s32 z, s32 radius);

s32 Zako_IsPlayerOutOfRange_8005656C(Zako *z, s32 x, s32 y, s32 zPos, s16 radius) {
    s32 ret;

    ret = 0;

    if (Zako_IsPlayerOutOfRangeY_8005650C(z, y) != 0) {
        ret = 1;
    } else if (radius != 0) {
        if (Player_WithinXZ_80057114(x, zPos, radius) == 0) {
            ret = 1;
        }
    }

    return ret;
}
