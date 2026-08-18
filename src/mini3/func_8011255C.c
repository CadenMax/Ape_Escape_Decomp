#include "ctx.h"

extern s32 D_80118C68;

s32 func_8011255C(void) {
    s32 temp_v0;

    temp_v0 = D_80118C68;
    D_80118C68 = 0;
    return temp_v0;
}
