#include "ctx.h"

typedef struct {
    s16 unk0;
    u8 unk2[4];
} Digits;

extern s16 D_800BCED2_crowdFadeRate;
extern s16 D_800BCD38[4];

void Boxing_SetCrowdFade_8011057C(s16 arg0) {
    D_800BCED2_crowdFadeRate = arg0;
}

void func_80110588(Digits *out, s16 v) {
    s16 i;
    s16 r;

    r = v;
    if (v < 0) {
        r = -v;
    }
    out->unk0 = r;
    for (i = 0; i < 4; i++) {
        out->unk2[i] = r / D_800BCD38[i];
        r = r % D_800BCD38[i];
    }
}
