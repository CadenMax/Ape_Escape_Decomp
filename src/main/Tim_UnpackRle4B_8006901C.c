#include "ctx.h"

extern u8 *Mem_Smalloc_8008C17C();

// Unpacks a second 4-bit run-length format (a byte with equal nibbles starts a run of next + 2) into a new Mem_Smalloc buffer. Called by Tim_LoadList_80068D70.
u8 *Tim_UnpackRle4B_8006901C(u8 *arg0, u32 arg1) {
    u8 *dst;
    u32 i;
    u32 j;
    u32 hi;
    u32 lo;
    u8 *p;
    u32 c;

    i = 0;
    dst = Mem_Smalloc_8008C17C(arg1);
    while ((i >> 1) < arg1) {
        c = *arg0;
        hi = c >> 4;
        lo = c & 0xF;
        if (hi == lo) {
            arg0++;
            for (j = 0; j < (u32)(*arg0 + 2); j++) {
                p = dst + (i >> 1);
                c = *p;
                if (i & 1) {
                    c &= 0xF0;
                    c |= hi;
                } else {
                    c &= 0xF;
                    c |= lo << 4;
                }
                *p = c;
                i++;
            }
            arg0++;
        } else {
            p = dst + (i >> 1);
            if (i & 1) {
                c = *p;
                i += 2;
                c &= 0xF0;
                c |= hi;
                *p = c;
                p++;
                c = *p;
                c &= 0xF;
                c |= lo << 4;
                *p = c;
            } else {
                *p = c;
                i += 2;
            }
            arg0++;
        }
    }
    return dst;
}
