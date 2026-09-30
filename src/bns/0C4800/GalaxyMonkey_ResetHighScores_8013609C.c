#include "ctx.h"

extern s32 D_8013F420[];
extern s32 *D_8013FDA0;

void GalaxyMonkey_ResetHighScores_8013609C(void) {
    D_8013F420[11] = 50000;
    D_8013F420[12] = 20000;
    D_8013FDA0[1] = 50000;
    D_8013FDA0[2] = 20000;
}
