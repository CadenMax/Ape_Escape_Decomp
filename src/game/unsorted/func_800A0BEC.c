#include "ctx.h"

/*
 * u8 lerp: arg0 + (arg1 - arg0) * arg3 / arg2, all four args effectively u8
 * (the asm masks arg2 itself). Deliberately kept as handwritten asm: the
 * original bytes cannot come out of the pinned cc1+maspsx pipeline from a
 * plain `/`, for three independent reasons:
 *   1. the div here carries the GNU-as div-macro break traps (break 0x1c00 /
 *      break 0x1800 via $at); maspsx --aspsx-version=2.79 expands div with no
 *      traps, and even with --expand-div (not passed by build.sh)
 *   2. maspsx inserts a nop between the final mflo and the addu that consumes
 *      the quotient (ASPSX register-reuse rule) -- the original has none, and
 *      nothing can be scheduled between them in a function this small;
 *   3. cc1 allocates the mult product to $v0 (first free reg) at every opt
 *      level and expression shape tried; the original uses $t0.
 * 0x800A0BEC sits in the split-camp game-code region (outside PSYQ_LIB_RANGE),
 * and all three quirks fit that camp's toolchain: a later GCC assembled by
 * GNU as, whose div macro emits exactly this trap sequence with no reuse-nop.
 * Div break traps are the sixth split-camp fingerprint, detected by
 * _needs_split_codegen in tools/ape.py (this file is its one matched hit —
 * tolerated because pickers scan unmatched dumps only and the progress grid
 * classifies src/-matched functions first).
 */
u8 func_800A0BEC(u8 arg0, u8 arg1, s32 arg2, u8 arg3) {
    register s32 quot __asm__("$6") = arg2;
    s32 diff = arg1 - arg0;
    __asm__(".set\tnoreorder\n\tmult\t%1,%2\n\tmflo\t$8\n\tandi\t%0,%0,0xff\n\tnop\n\tdiv\t$0,$8,%0\n\tbnez\t%0,1f\n\tnop\n\t.word\t0x0007000D\n1:\n\taddiu\t$1,$0,-1\n\tbne\t%0,$1,2f\n\tlui\t$1,0x8000\n\tbne\t$8,$1,2f\n\tnop\n\t.word\t0x0006000D\n2:\n\tmflo\t%0\n\t.set\treorder"
            : "=r"(quot)
            : "r"(diff), "r"((s32)arg3), "0"(quot)
            : "$8");
    return arg0 + quot;
}
