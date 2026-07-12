#include "ctx.h"

void func_80014408(void *a0, void *a1, int a2, void *a3)
{
    asm volatile ("lwc2 $9, 0(%0)" : : "r"(a0));
    asm volatile ("lwc2 $10, 4(%0)" : : "r"(a0));
    asm volatile ("lwc2 $11, 8(%0)" : : "r"(a0));
    asm volatile ("lwc2 $6, 0(%0)" : : "r"(a1));
    asm volatile ("mtc2 %0,$8" : : "r"(a2));
    asm volatile ("nop");
    asm volatile ("cop2 0x680029");
    asm volatile ("swc2 $22, 0(%0)" : : "r"(a3));
}
