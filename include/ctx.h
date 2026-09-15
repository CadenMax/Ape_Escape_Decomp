/*
 * ctx.h — shared context for Mizuchi-decompiled functions.
 *
 * Mizuchi compiles every candidate function with this content prepended
 * (see mizuchi.yaml getContextScript), and the integrator writes matched
 * files as `#include "ctx.h"` + the function, so the standalone build.sh
 * compile sees exactly what the pipeline compiled. Keep this header C89
 * and GCC 2.7.2-clean.
 *
 * GTE / COP2 code: match the TRANSFER FORM in the target, not just the operation.
 *
 *   mtc2 / mfc2 against a general register  -> gte_ldirv(), gte_stmacv(),
 *       gte_ldir1..3(), gte_ReadMac1..3()   (gte_extra.h) -- the value is
 *       already in a register; do NOT take its address
 *   lwc2 / swc2 against an offset           -> gte_ldv0(&v), gte_stsv(&v), ...
 *       (inline_n.h) -- these go through memory and emit $12-$14 as scratch
 *
 * Reaching for the inline_n.h memory macros when the target says mtc2 is the
 * single most common way a GTE function fails to match: it spills the arguments
 * to the stack and every instruction after that diverges. Reading MAC1-3 usually
 * also needs the results pinned to the argument registers -- see gte_extra.h.
 */
#ifndef CTX_H
#define CTX_H

#include "inline_n.h"
#include "gte_extra.h"
#include "inline_x.h"

typedef unsigned char u8;
typedef unsigned short u16;
typedef unsigned int u32;
typedef signed char s8;
typedef signed short s16;
typedef signed int s32;

typedef volatile u8 vu8;
typedef volatile u16 vu16;
typedef volatile u32 vu32;
typedef volatile s8 vs8;
typedef volatile s16 vs16;
typedef volatile s32 vs32;

/* the game's hand-written 24-bit P_TAG address macros (uses u8/u32 above) */
#include "tag24.h"

/* PSY-Q libgte types (operands of the gte_* macros) */
typedef struct {
    long vx, vy, vz;
    long pad;
} VECTOR;

typedef struct {
    short vx, vy, vz;
    short pad;
} SVECTOR;

typedef struct {
    unsigned char r, g, b, cd;
} CVECTOR;

typedef struct {
    short vx, vy;
} DVECTOR;

typedef struct {
    short m[3][3];
    long t[3];
} MATRIX;

#endif /* CTX_H */
