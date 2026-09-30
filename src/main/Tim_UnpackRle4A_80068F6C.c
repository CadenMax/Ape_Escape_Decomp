#include "ctx.h"

extern u8 *Mem_Smalloc_8008C17C();

// Unpacks 4-bit run-length data (count in the low nibble, value in the high nibble) into a new Mem_Smalloc buffer of arg1 bytes. Called by Tim_LoadList_80068D70.
u8 *Tim_UnpackRle4A_80068F6C(u8 *arg0, u32 arg1) {
    u8 *dst;
    u32 i;
    u32 j;
    u32 count;
    u32 val;
    u32 hi;
    u8 *p;
    u32 c;

    i = 0;
    dst = Mem_Smalloc_8008C17C(arg1);
    while ((i >> 1) < arg1) {
        count = *arg0 & 0xF;
        val = *arg0 >> 4;
        hi = val << 4;
        j = 0;
        do {
            p = dst + (i >> 1);
            c = *p;
            if (i & 1) {
                c &= 0xF0;
                c |= val;
            } else {
                c &= 0x0F;
                c |= hi;
            }
            *p = c;
            j++;
            i++;
        } while (count >= j);
        arg0++;
    }
    return dst;
}
