#include "ctx.h"

extern s32 D_800BF040;

// Sets D_800BF040; Pause_Run passes 1 when the pause opens, Radar_DrawMonkeyInfo passes 0. Nothing reads D_800BF040.
void SetUnreadGlobal_80082310(s32 value) {
    D_800BF040 = value;
}
