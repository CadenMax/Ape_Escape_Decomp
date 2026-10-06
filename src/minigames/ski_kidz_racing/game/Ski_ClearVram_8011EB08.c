#include "ctx.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

extern void VSync(int);
extern void SetDispMask(int);
extern void ClearImage(Rect16 *, int, int, int);

void Ski_ClearVram_8011EB08(void) {
    Rect16 rect;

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
