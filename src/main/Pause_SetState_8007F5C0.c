#include "ctx.h"

extern s8 D_800BF034_pause;

void Pause_SetState_8007F5C0(s8 state) {
    D_800BF034_pause = state;
}
