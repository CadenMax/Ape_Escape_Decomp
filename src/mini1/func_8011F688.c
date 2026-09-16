#include "ctx.h"

extern s32 D_800BCF08;
extern void func_8011E9FC(s32);

void func_8011F688(void) {
    if (D_800BCF08 != 0) {
        func_8011E9FC(0);
    }
}
