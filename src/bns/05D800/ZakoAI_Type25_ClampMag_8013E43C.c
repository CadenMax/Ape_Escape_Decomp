#include "ctx.h"

extern int abs(int);

s32 ZakoAI_Type25_ClampMag_8013E43C(s32 arg0, s32 arg1) {
    s32 magnitude;

    magnitude = abs(arg0);
    if (arg1 >= magnitude) {
        return arg0;
    }
    if (arg0 <= 0) {
        goto negative;
    } else {
        return arg1;
    }
negative:
    return -arg1;
}
