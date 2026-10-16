#include "ctx.h"

extern s32 D_800DFD80[];

s32 func_8009640C(s32 arg0) {
    register s32 addr __asm__("$2");
    register s32 base __asm__("$3");
    s32 mask;
    s32 val;

    // inline asm: pins the index/address computation ahead of the mask and the load (plain C schedules
    // the lw before the mask); needed for the byte match
    __asm__("lui %1, %%hi(D_800DFD80)\n\taddiu %1, %1, %%lo(D_800DFD80)\n\tsll %0, %2, 11\n\tsra %0, %0, 16\n\tsll %0, %0, 2\n\taddu %0, %0, %1"
            : "=&r"(addr), "=&r"(base)
            : "r"(arg0));
    mask = 1 << (arg0 & 0x1F);
    val = *(s32 *)addr;
    return (val & mask) != 0;
}
