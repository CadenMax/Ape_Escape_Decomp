/*
 * inline_x.h — PSY-Q SDK inline GTE macros, extension set.
 *
 * Vendored verbatim from FoxdieTeam/mgs_reversing (source/include/inline_x.h) —
 * a reproduction of Sony's official PSYQ SDK header. Companion to inline_n.h;
 * added 2026-07-09.
 */

/* additional functions */ */

#define gte_read_opz( r0 ) __asm__ volatile (                   \
        "mfc2   %0, $24"                                        \
        : "=r"( r0 ) )

#define gte_ldVXY0( r0 ) __asm__ volatile (                     \
        "mtc2   %0, $0"                                         \
        :                                                       \
        : "r"( r0 ) )

#define gte_ldVZ0( r0 ) __asm__ volatile (                      \
        "mtc2   %0, $1"                                         \
        :                                                       \
        : "r"( r0 ) )

#define gte_ldVXY1( r0 ) __asm__ volatile (                     \
        "mtc2   %0, $2"                                         \
        :                                                       \
        : "r"( r0 ) )

#define gte_ldVZ1( r0 ) __asm__ volatile (                      \
        "mtc2   %0, $3"                                         \
        :                                                       \
        : "r"( r0 ) )

#define gte_ldVXY2( r0 ) __asm__ volatile (                     \
        "mtc2   %0, $4"                                         \
        :                                                       \
        : "r"( r0 ) )

#define gte_ldVZ2( r0 ) __asm__ volatile (                      \
        "mtc2   %0, $5"                                         \
        :                                                       \
        : "r"( r0 ) )

#define gte_ldVXYZ0( r0, r1 ) __asm__ volatile (                \
        "mtc2   %0, $0;"                                        \
        "mtc2   %1, $1;"                                        \
        :                                                       \
        : "r"( r0 ), "r"( r1 ) )

#define gte_ldVXYZ1( r0, r1 ) __asm__ volatile (                \
        "mtc2   %0, $2;"                                        \
        "mtc2   %1, $3;"                                        \
        :                                                       \
        : "r"( r0 ), "r"( r1 ) )

#define gte_ldVXYZ2( r0, r1 ) __asm__ volatile (                \
        "mtc2   %0, $4;"                                        \
        "mtc2   %1, $5;"                                        \
        :                                                       \
        : "r"( r0 ), "r"( r1 ) )

/* clang-format on */
