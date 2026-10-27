#include "ctx.h"
#include "libgpu.h"
#include "libetc.h"

void Ski_ClearVram_8011EB08(void) {
    RECT rect;

    VSync(0);
    SetDispMask(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x400;
    rect.h = 0x200;
    ClearImage(&rect, 0, 0, 0);
    rect.y = 0x1FF;
    rect.x = 0;
    rect.w = 0x400;
    rect.h = 1;
    ClearImage(&rect, 0, 0, 0);
}
