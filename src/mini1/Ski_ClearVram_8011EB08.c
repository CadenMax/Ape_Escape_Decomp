#include "ctx.h"

typedef struct Rect16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

extern void func_8012C4F8(int);
extern void func_8012515C(int);
extern void func_80125378(Rect16 *, int, int, int);

void Ski_ClearVram_8011EB08(void) {
    Rect16 rect;

    func_8012C4F8(0);
    func_8012515C(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x400;
    rect.h = 0x200;
    func_80125378(&rect, 0, 0, 0);
    rect.y = 0x1FF;
    rect.x = 0;
    rect.w = 0x400;
    rect.h = 1;
    func_80125378(&rect, 0, 0, 0);
}
