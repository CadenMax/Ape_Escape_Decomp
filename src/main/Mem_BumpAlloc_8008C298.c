#include "ctx.h"

extern u8 *D_800DF858_bumpPtr;
extern u8 *Mem_Smalloc_8008C17C(void);

u8 *Mem_BumpAlloc_8008C298(s32 arg0) {
    u8 *ptr;
    u8 *ret;

    ptr = D_800DF858_bumpPtr;
    if ((u32) (ptr + arg0) > 0x801027FFU) {
        ret = Mem_Smalloc_8008C17C();
    } else {
        D_800DF858_bumpPtr = ptr + (((arg0 + 3) >> 2) * 4);
        ret = ptr;
    }
    return ret;
}
