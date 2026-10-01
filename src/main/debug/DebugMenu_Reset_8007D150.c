#include "ctx.h"

extern s16 D_800BF020_debugWindowCount;
extern s16 D_800BF022_debugFocusWindow;
extern s16 D_800BF024_debugRepeatTimer;

void DebugMenu_Reset_8007D150(void) {
    D_800BF020_debugWindowCount = 0;
    D_800BF022_debugFocusWindow = 0;
    D_800BF024_debugRepeatTimer = 1;
}
