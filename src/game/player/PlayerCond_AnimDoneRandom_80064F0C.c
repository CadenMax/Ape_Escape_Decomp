#include "ctx.h"

extern u16 D_800AE9D0_rand1;
extern s32 PlayerCond_AnimDone_80065BCC(void);

s32 PlayerCond_AnimDoneRandom_80064F0C(void) {
    s32 ret;
    u16 val;

    val = (D_800AE9D0_rand1 * 5) + 1;
    D_800AE9D0_rand1 = val;
    ret = 0;

    if ((val >> 8) & 1) {
        ret = PlayerCond_AnimDone_80065BCC() != 0;
    }

    return ret;
}
