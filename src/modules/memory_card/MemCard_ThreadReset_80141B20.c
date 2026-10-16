#include "ctx.h"

extern s16 D_80141BBC_threadActive;

s32 MemCard_ThreadReset_80141B20(void) {
    D_80141BBC_threadActive = 0;
    return 0;
}
