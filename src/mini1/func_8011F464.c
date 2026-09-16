#include "ctx.h"

extern u16 D_800BCED4;
extern void func_80133A6C(s32);

void func_8011F464(void) {
    func_80133A6C(((D_800BCED4 >> 1) ^ 1) & 1);
}
