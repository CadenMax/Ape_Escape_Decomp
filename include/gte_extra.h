/*
 * gte_extra.h — a few GTE control-register accessors NOT present in the vendored
 * inline_n.h / inline_x.h (PSYQ SDK's own full C library, libgte.c, sets these through
 * a higher-level init routine rather than a raw inline macro). These are NOT from Sony's
 * SDK — written locally in the same style, only for registers this project actually
 * touches. Added 2026-07-09.
 */

/* ZSF4 (Z scale factor 4) and ZSF3 (Z scale factor 3) — used alongside AVSZ4/AVSZ3 for
 * depth averaging. Control reg numbers per the standard GTE layout (ctc2 rt, $30 / $29). */
#define gte_SetZScaleFactor4( r0 ) __asm__ volatile ( \
        "ctc2   %0, $30"                              \
        :                                             \
        : "r"( r0 ) )

#define gte_SetZScaleFactor3( r0 ) __asm__ volatile ( \
        "ctc2   %0, $29"                              \
        :                                             \
        : "r"( r0 ) )

/* Plain register read of OTZ (average Z result, GTE data reg 7) into a C variable — the
 * vendored headers only provide gte_stotz() (store straight to memory via swc2), not a
 * read into a general-purpose register. */
#define gte_ReadOtz( r0 ) __asm__ volatile ( \
        "mfc2   %0, $7"                      \
        : "=r"( r0 ) )
