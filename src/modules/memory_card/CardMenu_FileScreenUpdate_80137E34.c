#include "ctx.h"

extern s32 CardMenu_FileScreenStep_80137E64(void);

s32 CardMenu_FileScreenUpdate_80137E34(void) {
    s32 v = CardMenu_FileScreenStep_80137E64();
    if (v != 0) {
        return v;
    }

    return 0;
}
