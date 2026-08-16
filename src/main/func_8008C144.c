#include "ctx.h"

extern s32 D_800BF750[64];

void func_8008C144(s32 arg0) {
    s32 *p;
    s32 i;

    i = 0;
    p = D_800BF750;
    do {
        if (*p == arg0) {
            *p = 0;
        }
        i++;
        p++;
    } while (i < 0x40);
}
