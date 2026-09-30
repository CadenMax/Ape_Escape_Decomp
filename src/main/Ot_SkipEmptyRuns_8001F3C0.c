#include "ctx.h"

void Ot_SkipEmptyRuns_8001F3C0(u32 arg0) {
    u32 base;
    u32 *ptr;
    u32 *found;

    base = arg0 & 0xFFFFFF;
    found = (u32 *)0;
    for (ptr = (u32 *)(base + 0x3FFC); base < (u32)ptr; ptr--) {
        if (found == (u32 *)0) {
            if ((*ptr & 0xFFFFFF) == (u32)(ptr - 1)) {
                found = ptr;
            }
        } else if ((*ptr & 0xFFFFFF) != (u32)(ptr - 1)) {
            *found = (*found & 0xFF000000) | ((u32)ptr & 0xFFFFFF);
            found = (u32 *)0;
        }
    }
}
