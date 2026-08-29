#include "ctx.h"

extern s16 D_8013AF8E;
extern s32 D_800E53E0[];

s32 func_8013A418(void) {
    if (D_8013AF8E != 1) {
        return 0;
    }
    return (D_800E53E0[0x58] & D_800E53E0[0x56] & 0x60) != 0;
}
