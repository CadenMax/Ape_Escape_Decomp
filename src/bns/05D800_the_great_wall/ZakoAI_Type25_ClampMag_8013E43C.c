#include "ctx.h"

extern int abs(int);

s32 ZakoAI_Type25_ClampMag_8013E43C(s32 value, s32 limit) {
    s32 magnitude;

    magnitude = abs(value);
    if (limit >= magnitude) {
        return value;
    }
    if (value <= 0) {
        goto negative;
    } else {
        return limit;
    }
negative:
    return -limit;
}
