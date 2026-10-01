#include "ctx.h"

extern s32 MemCard_FileScreenStep_80137E64(void);

s32 MemCard_FileScreenUpdate_80137E34(void) {
    s32 v = MemCard_FileScreenStep_80137E64();
    if (v != 0) {
        return v;
    }
    return 0;
}
