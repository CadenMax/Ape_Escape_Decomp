#include "ctx.h"

extern u8 D_80100334_errFmt[];
extern void printf(u8 *, s32);

// name: printed with %s, as Ski_LoadFile passes a file name (callers declare this void(void))
void Ski_Fatal_8011F598(s32 name) {
    if (name != 0) {
        printf(D_80100334_errFmt, name);
    }
    *(s16 *)0x801FFFFF = 0;
}
