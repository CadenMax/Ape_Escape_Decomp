#include "ctx.h"

extern s16 D_8011644C;
extern s16 D_8011644E;

u32 func_80109C1C(s16 x, s16 y) {
    x = (x < 0) ? 0 : ((x > D_8011644C - 1) ? D_8011644C - 1 : x);
    y = (y < 0) ? 0 : ((y > D_8011644E - 1) ? D_8011644E - 1 : y);
    return 0xE3000000 | ((y & 0x3FF) << 10) | (x & 0x3FF);
}
