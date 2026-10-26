#include "ctx.h"

typedef struct {
    s16 value;                          // abs(v)
    u8 digits[4];                       // 4 decimal digits of value, most significant first
} Digits;

extern s16 D_80135DD6_crowdFadeRate;
extern s16 D_80135C3C_digitDivisors2[4];

void Boxing_SetCrowdFade_8011057C(s16 rate) {
    D_80135DD6_crowdFadeRate = rate;
}

void Boxing_SetNumber_80110588(Digits *out, s16 v) {
    s16 i;
    s16 r;

    r = v;

    if (v < 0) {
        r = -v;
    }

    out->value = r;

    for (i = 0; i < 4; i++) {
        out->digits[i] = r / D_80135C3C_digitDivisors2[i];
        r = r % D_80135C3C_digitDivisors2[i];
    }
}
