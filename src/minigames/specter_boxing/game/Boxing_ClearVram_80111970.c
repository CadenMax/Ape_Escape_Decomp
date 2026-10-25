#include "ctx.h"
#include "libgpu.h"

extern void VSync(s32);
extern void SetDispMask(s32);
extern void ClearImage(RECT *, s32, s32, s32);

void Boxing_ClearVram_80111970(void) {
    RECT rect;

    VSync(0);
    SetDispMask(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x400;
    rect.h = 0x200;
    ClearImage(&rect, 0, 0, 0);
    rect.x = 0;
    rect.y = 0x1FF;
    rect.w = 0x400;
    rect.h = 1;
    ClearImage(&rect, 0, 0, 0);
}
