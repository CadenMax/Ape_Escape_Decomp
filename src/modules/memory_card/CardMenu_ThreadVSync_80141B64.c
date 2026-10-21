#include "ctx.h"
extern s16 D_80141BBC_threadActive;
extern s32 *D_80141BB4_currentTcbSlot;
extern s32 D_80141BB0_mainTcb;
s32 CardMenu_ThreadVSync_80141B64(void) {
    if (D_80141BBC_threadActive != 0) {
        *D_80141BB4_currentTcbSlot = D_80141BB0_mainTcb;
    }

    return 0;
}
