#include "ctx.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

extern void func_80125378(Rect16 *rect, s32 r, s32 g, s32 b);

void Ski_ClearFrameBuffers_8011EB8C(void) {
    Rect16 rect;

    rect.x = 0;
    rect.y = 0;
    rect.w = 0x140;
    rect.h = 0x200;
    func_80125378(&rect, 0, 0, 0);
    rect.y = 0x1FF;
    rect.x = 0;
    rect.w = 0x140;
    rect.h = 1;
    func_80125378(&rect, 0, 0, 0);
}
