#include "ctx.h"

extern u8 *D_800B4DC0;

s32 func_80034A14(s16 arg0) {
    register u32 addr __asm__("$2");
    register u32 base __asm__("$3");
    register u32 mask __asm__("$5");
    s32 idx;

    mask = 0x1800C;
    idx = arg0;
    __asm__("lui %1, %%hi(D_800B4DC0)\n\tsll %0, %2, 1\n\taddu %0, %0, %2\n\tlw %1, %%lo(D_800B4DC0)(%1)\n\tsll %0, %0, 3\n\taddu %0, %0, %1"
            : "=&r"(addr), "=&r"(base)
            : "r"(idx));
    return (*(u32 *)addr & mask) != 0;
}
