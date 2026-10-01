#include "ctx.h"

typedef struct {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} MyRect;

extern void func_801209D8(s32);
extern void func_8011964C(s32);
extern void func_80119868(MyRect *, s32, s32, s32);

void Boxing_ClearVram_80111970(void) {
    MyRect rect;

    func_801209D8(0);
    func_8011964C(0);
    rect.x = 0;
    rect.y = 0;
    rect.w = 0x400;
    rect.h = 0x200;
    func_80119868(&rect, 0, 0, 0);
    rect.x = 0;
    rect.y = 0x1FF;
    rect.w = 0x400;
    rect.h = 1;
    func_80119868(&rect, 0, 0, 0);
}
