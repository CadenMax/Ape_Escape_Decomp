#include "ctx.h"

extern s16 D_800BF020_debugWindowCount;
extern s16 D_800BF022;
extern s16 D_800BF024;

void DebugMenu_Reset_8007D150(void) {
    D_800BF020_debugWindowCount = 0;
    D_800BF022 = 0;
    D_800BF024 = 1;
}
