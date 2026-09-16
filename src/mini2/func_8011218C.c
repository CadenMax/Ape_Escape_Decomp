#include "ctx.h"

extern s32 D_800BCE00;
extern void func_80127F4C(s32);

void func_8011218C(void) {
    func_80127F4C((D_800BCE00 ^ 1) & 1);
}
