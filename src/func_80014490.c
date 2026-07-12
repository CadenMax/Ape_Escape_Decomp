#include "ctx.h"

void *func_80014490(void *a0, void *a1)
{
    register void *p asm("$5");
    p = a1;
    asm volatile ("lwc2 $9, 0(%0)" : : "r"(a0));
    asm volatile ("lwc2 $10, 4(%0)" : : "r"(a0));
    asm volatile ("lwc2 $11, 8(%0)" : : "r"(a0));
    asm volatile ("nop");
    asm volatile ("cop2 0xA80428");
    asm volatile ("swc2 $25, 0(%0)" : : "r"(p));
    asm volatile ("swc2 $26, 4(%0)" : : "r"(p));
    asm volatile ("swc2 $27, 8(%0)" : : "r"(p));
    return p;
}
