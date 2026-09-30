#include "ctx.h"

/* Rotation matrix control registers (ctc2 $0..$4) written one at a time from a
 * general register -- inline_n.h's gte_SetRotMatrix only loads from memory.
 * Local, same style as gte_extra.h. */
#define gte_ldR11R12( r0 ) __asm__ volatile ( \
        "ctc2   %0, $0"                       \
        :                                     \
        : "r"( r0 ) )

#define gte_ldR13R21( r0 ) __asm__ volatile ( \
        "ctc2   %0, $1"                       \
        :                                     \
        : "r"( r0 ) )

#define gte_ldR22R23( r0 ) __asm__ volatile ( \
        "ctc2   %0, $2"                       \
        :                                     \
        : "r"( r0 ) )

#define gte_ldR31R32( r0 ) __asm__ volatile ( \
        "ctc2   %0, $3"                       \
        :                                     \
        : "r"( r0 ) )

#define gte_ldR33( r0 ) __asm__ volatile ( \
        "ctc2   %0, $4"                    \
        :                                  \
        : "r"( r0 ) )

void GalaxyMonkey_SetSpreadRotation_80139880(s32 arg0) {
    s32 a, b;

    a = 0x04690F61;
    if (arg0 != 0) a = 0xFB970F61;
    b = 0xFB970000;
    if (arg0 != 0) b = 0x04690000;
    gte_ldR11R12(a);
    gte_ldR13R21(b);
    a = 0xF61;
    b = 0;
    gte_ldR22R23(a);
    gte_ldR31R32(b);
    a = 0x1000;
    gte_ldR33(a);
}
