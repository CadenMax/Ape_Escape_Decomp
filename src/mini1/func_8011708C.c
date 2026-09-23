#include "ctx.h"

void func_80123688(s16, s16);

void func_8011708C(u8 *arg0, s16 arg1, s16 arg2) {
    if (!(*(u16 *)(arg0 + 0x34) & 0x100)) {
        func_80123688(arg1, arg2);
    }
}
