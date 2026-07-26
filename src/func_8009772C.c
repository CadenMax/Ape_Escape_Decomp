#include "ctx.h"

extern s16 D_800B3918[];
extern s16 D_800E00D0;

s16 func_8009772C(s32 arg0) {
    __asm__(
        "lui $2, %hi(D_800B3918)\n"
        "addiu $2, $2, %lo(D_800B3918)\n"
        "sll $4, $4, 1\n"
        "addu $4, $4, $2\n"
        "lh $2, 0($4)\n"
        "jr $31\n"
        "nop\n"
    );
    return D_800E00D0;
}
