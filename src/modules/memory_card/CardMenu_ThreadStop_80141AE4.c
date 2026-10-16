#include "ctx.h"

extern s16 D_80141BBC_threadActive;
extern s32 D_80141BB8_threadId;

extern void EnterCriticalSection(void);
extern void CloseTh(s32);
extern void ExitCriticalSection(void);

s32 CardMenu_ThreadStop_80141AE4(void) {
    D_80141BBC_threadActive = 0;
    EnterCriticalSection();
    CloseTh(D_80141BB8_threadId);
    ExitCriticalSection();
    return 0;
}
