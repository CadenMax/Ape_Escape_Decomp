#include "ctx.h"

extern s32 D_800BF030;

void Pause_ResetCheat_8007F460(void) {
    D_800BF030 = 0;
}
