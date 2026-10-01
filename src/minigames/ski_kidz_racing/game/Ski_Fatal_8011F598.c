#include "ctx.h"

extern u8 D_80100334_errFmt[];
extern void func_80123B78(u8 *, s32);

void Ski_Fatal_8011F598(s32 code) {
    if (code != 0) {
        func_80123B78(D_80100334_errFmt, code);
    }
    *(s16 *)0x801FFFFF = 0;
}
