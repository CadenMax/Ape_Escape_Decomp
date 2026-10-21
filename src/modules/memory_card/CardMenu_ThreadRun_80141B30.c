#include "ctx.h"

extern s16 D_80141BBC_threadActive;
extern s32 D_80141BB8_threadId;
extern void func_8002F270(s32);

s32 CardMenu_ThreadRun_80141B30(void) {
    if (D_80141BBC_threadActive != 0) {
        func_8002F270(D_80141BB8_threadId);
    }

    return 0;
}
