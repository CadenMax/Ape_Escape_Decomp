#include "ctx.h"
#include "libgpu.h"
#include "ski.h"

void Ski_ClearFrameBuffers_8011EB8C(void) {
    RECT rect;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x200;
    ClearImage(&rect, 0, 0, 0);
    // row 0x1FF is already inside the first rect
    rect.y = 0x1FF;
    rect.x = 0;
    rect.w = 0x140;
    rect.h = 1;
    ClearImage(&rect, 0, 0, 0);
}
