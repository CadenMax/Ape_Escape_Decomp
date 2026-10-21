#include "ctx.h"

typedef struct {
    u8 len;                             // step length in 24-frame units
    u8 move;                            // step's foot/jump move for Banana_DancerSetMove_80104234
    u8 r0, g0, b0;                      // arm 0 (dst, mode, dur) for Banana_DancerSetArms_80104390
    u8 r1, g1, b1;                      // arm 1 (dst, mode, dur)
} DanceStep;

typedef struct {
    u8 pad0[0x85DC];
    u8 stepIndex;                       // current step of the pattern
    u8 pad85DD[0x85EC - 0x85DD];
    DanceStep *pattern;                  // current dance pattern (array of 8-byte steps)
} Obj;

extern void Banana_DancerSetArms_80104390(void *, u8, u8, u8, u8, u8, u8);

s32 Banana_GameCueStep_80105CDC(Obj *o) {
    s32 i;

    for (i = 0; i < 2; i++) {
        Banana_DancerSetArms_80104390((u8 *)o + 0x234 + i * 0x250,
                      o->pattern[o->stepIndex].r0, o->pattern[o->stepIndex].g0, o->pattern[o->stepIndex].b0,
                      o->pattern[o->stepIndex].r1, o->pattern[o->stepIndex].g1, o->pattern[o->stepIndex].b1);
    }

    return o->pattern[o->stepIndex].len * 24;
}
