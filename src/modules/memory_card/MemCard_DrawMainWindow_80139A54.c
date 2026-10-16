#include "ctx.h"

// Callers pass one argument (0 or 4); it is not read.
s32 MemCard_DrawMainWindow_80139A54(void) {
    MemCard_DrawWindow_80136160(0xC, 0x14, 0x160, 0xC4);
    return 0;
}
