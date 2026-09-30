#include "ctx.h"

extern s32 D_801366D4_iqY[16];
extern s32 D_80136714_iqC[16];
extern s32 D_80136758_dct[32];

s32 *DecDCTGetEnv_80136034(s32 *arg0) {
    s32 *dst;
    s32 *src;
    s32 i;

    dst = arg0;
    src = D_801366D4_iqY;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 16;
    src = D_80136714_iqC;
    for (i = 15; i != -1; i--) {
        *dst++ = *src++;
    }
    dst = arg0 + 32;
    src = D_80136758_dct;
    for (i = 31; i != -1; i--) {
        *dst++ = *src++;
    }
    return arg0;
}
