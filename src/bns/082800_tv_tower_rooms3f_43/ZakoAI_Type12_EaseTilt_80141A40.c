#include "ctx.h"

void ZakoAI_Type12_EaseTilt_80141A40(s16 *p, s32 a) {
    if (*p > 0) {
        *p -= 5;
        if (*p > a) {
            *p = a;
        }
    } else if (*p < 0) {
        *p += 5;
        if (*p < -a) {
            *p = -a;
        }
    }
}
