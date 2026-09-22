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

/* IR1-IR3 (data regs 9-11) written from a general-purpose register, and MAC1-MAC3
 * (data regs 25-27) read back into one. The vendored headers cover this pair of
 * transfers only through memory -- gte_ldsv()/gte_stsv() take a POINTER and go via
 * lwc2/swc2 with $12-$14 as scratch -- and inline_x.h's register-taking family stops
 * at VXY0..VZ2 (data regs 0-5). Game code that hands the GTE values already in
 * registers therefore had no macro to compile to `mtc2 a0, $9`, and a decompile of it
 * could only spill to the stack and emit lwc2/swc2 instead: a 13-function batch of
 * GTE code failed 13/13 that way on 2026-09-08 before these existed. Added then. */
#define gte_ldir1( r0 ) __asm__ volatile ( \
        "mtc2   %0, $9"                    \
        :                                  \
        : "r"( r0 ) )

#define gte_ldir2( r0 ) __asm__ volatile ( \
        "mtc2   %0, $10"                   \
        :                                  \
        : "r"( r0 ) )

#define gte_ldir3( r0 ) __asm__ volatile ( \
        "mtc2   %0, $11"                   \
        :                                  \
        : "r"( r0 ) )

#define gte_ReadMac1( r0 ) __asm__ volatile ( \
        "mfc2   %0, $25"                      \
        : "=r"( r0 ) )

#define gte_ReadMac2( r0 ) __asm__ volatile ( \
        "mfc2   %0, $26"                      \
        : "=r"( r0 ) )

#define gte_ReadMac3( r0 ) __asm__ volatile ( \
        "mfc2   %0, $27"                      \
        : "=r"( r0 ) )

/* The three-at-once forms, which is how game code actually uses them: the GTE needs a
 * hazard nop BETWEEN consecutive IR writes (one macro per register cannot express that
 * without also emitting a trailing nop the original does not have), and reading MAC1-3
 * as one asm block lets the register allocator put all three results back in the
 * argument registers the way the original does.
 *
 * Reading MAC1-3 usually needs the results pinned with register variables --
 *
 *     register s32 mac1 asm("$4");
 *     register s32 mac2 asm("$5");
 *     register s32 mac3 asm("$6");
 *     gte_ldirv(x, y, z); gte_sqr0(); gte_stmacv(mac1, mac2, mac3);
 *
 * because a plain "=r" lets GCC pick $2/$3 for the first two results, while the
 * original keeps all three in the argument registers the inputs just vacated.
 * func_80046638 is the worked example: identical structure, and only the pinning
 * makes it byte-identical. */
#define gte_ldirv( r0, r1, r2 ) __asm__ volatile ( \
        "mtc2   %0, $9;"                           \
        "nop;"                                     \
        "mtc2   %1, $10;"                          \
        "nop;"                                     \
        "mtc2   %2, $11"                           \
        :                                          \
        : "r"( r0 ), "r"( r1 ), "r"( r2 ) )

#define gte_stmacv( r0, r1, r2 ) __asm__ volatile ( \
        "mfc2   %0, $25;"                           \
        "mfc2   %1, $26;"                           \
        "mfc2   %2, $27"                            \
        : "=r"( r0 ), "=r"( r1 ), "=r"( r2 ) )

/* SZ3 (data reg 19) and SXY2 (data reg 14) read into a general-purpose register after
 * an rtps: the vendored headers only store them to memory (gte_stsz3 / gte_stsxy2).
 * MINI2's func_8010C1C8 sizes a billboard from them (2026-09-16). */
#define gte_ReadSZ3( r0 ) __asm__ volatile ( \
        "mfc2   %0, $19"                     \
        : "=r"( r0 ) )

/* The same read with the destination also named as an input ("0"), which keeps
 * the variable live around the loop it sits in. MINI1's func_8010C6D0 needs the
 * register pressure that creates (z pinned in $a2, the height-map base pushed
 * to $s0); the plain form lets z take $v0 and shifts every register after it. */
#define gte_ReadSZ3_io( r0 ) __asm__ volatile ( \
        "mfc2   %0, $19"                        \
        : "=r"( r0 ) : "0"( r0 ) )

#define gte_ReadSXY2( r0 ) __asm__ volatile ( \
        "mfc2   %0, $14"                      \
        : "=r"( r0 ) )

/* Both rtps results at once, with the trailing hazard nop the original carries
 * before the first use (MINI2 func_8010C1C8). */
#define gte_ReadSZ3SXY2( r0, r1 ) __asm__ volatile ( \
        "mfc2   %0, $19;"                            \
        "mfc2   %1, $14;"                            \
        "nop"                                        \
        : "=r"( r0 ), "=r"( r1 ) )

/* Memory-operand forms of gte_ldv0 / gte_stsxy. inline_n.h's versions take the
 * pointer in a register and always emit a 0 offset, so the compiler has to
 * materialise the element address first; the original folds it into the
 * instruction (`lwc2 $0, 0x20(s0)`, `swc2 $14, 0xA(a2)` -- bns.0C4800's
 * 80139AB4 / 801398C8 / 8013B96C / 8013D07C, 2026-09-23). Written locally in
 * the same style, not from Sony's SDK. r0 is an SVECTOR * (ldv0) or any
 * pointer to the 32-bit SXY destination (stsxy). */
#define gte_ldv0_m( r0 ) __asm__ volatile (                     \
        "lwc2   $0, %0;"                                        \
        "lwc2   $1, %1"                                         \
        :                                                       \
        : "m"( (r0)->vx ), "m"( (r0)->vz ) )

#define gte_stsxy_m( r0 ) __asm__ volatile (                    \
        "swc2   $14, %0"                                        \
        : "=m"( *(long *)(r0) ) )
