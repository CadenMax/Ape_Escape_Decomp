#include "ctx.h"

void func_80014524(void *a0, void *a1, void *a2)
{
    asm volatile(
        "cfc2 $13, $0\n\t"
        "cfc2 $14, $2\n\t"
        "cfc2 $15, $4\n\t"
        "lw $8, 0(%0)\n\t"
        "lw $9, 4(%0)\n\t"
        "lw $10, 8(%0)\n\t"
        "ctc2 $8, $0\n\t"
        "ctc2 $9, $2\n\t"
        "ctc2 $10, $4\n\t"
        "lwc2 $11, 8(%1)\n\t"
        "lwc2 $9, 0(%1)\n\t"
        "lwc2 $10, 4(%1)\n\t"
        "nop\n\t"
        "cop2 0x178000C\n\t"
        "swc2 $25, 0(%2)\n\t"
        "swc2 $26, 4(%2)\n\t"
        "swc2 $27, 8(%2)\n\t"
        "ctc2 $13, $0\n\t"
        "ctc2 $14, $2\n\t"
        "ctc2 $15, $4"
        : : "r"(a0), "r"(a1), "r"(a2)
        : "$8", "$9", "$10", "$13", "$14", "$15");
}
