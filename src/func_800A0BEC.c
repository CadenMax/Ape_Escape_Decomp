#include "ctx.h"

u8 func_800A0BEC(u8 arg0, u8 arg1, s32 arg2, u8 arg3) {
    register s32 quot __asm__("$6") = arg2;
    s32 diff = arg1 - arg0;
    __asm__(".set\tnoreorder\n\tmult\t%1,%2\n\tmflo\t$8\n\tandi\t%0,%0,0xff\n\tnop\n\tdiv\t$0,$8,%0\n\tbnez\t%0,1f\n\tnop\n\t.word\t0x0007000D\n1:\n\taddiu\t$1,$0,-1\n\tbne\t%0,$1,2f\n\tlui\t$1,0x8000\n\tbne\t$8,$1,2f\n\tnop\n\t.word\t0x0006000D\n2:\n\tmflo\t%0\n\t.set\treorder"
            : "=r"(quot)
            : "r"(diff), "r"((s32)arg3), "0"(quot)
            : "$8");
    return arg0 + quot;
}
