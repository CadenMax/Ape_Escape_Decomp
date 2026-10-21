#include "ctx.h"

extern u8 *D_800DF858_bumpPtr;
extern u8 *Mem_Smalloc_8008C17C(void);

// Mem_Smalloc takes the size (Mem_Smalloc_8008C17C.c:11); it is declared (void) here and the call relies on a0 still holding `size`.
u8 *Mem_BumpAlloc_8008C298(s32 size) {
    u8 *ptr;
    u8 *ret;

    ptr = D_800DF858_bumpPtr;
    if ((u32) (ptr + size) > 0x801027FFU) {
        ret = Mem_Smalloc_8008C17C();
    } else {
        D_800DF858_bumpPtr = ptr + (((size + 3) >> 2) * 4);
        ret = ptr;
    }

    return ret;
}
