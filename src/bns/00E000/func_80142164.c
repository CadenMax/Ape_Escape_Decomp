#include "ctx.h"

extern u32 D_80142504;
extern u32 D_80142508;

s32 func_80142164(void) {
    u32 t;

    t = *(volatile u16 *)0x1F801120;
    if (t < D_80142504) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            t += *(volatile u16 *)0x1F801128;
        } else {
            t += 0x10000;
        }
    }
    if (*(volatile u16 *)0x1F801124 & 0x200) {
        return (t - D_80142504) >= D_80142508;
    }
    return ((t - D_80142504) >> 3) >= D_80142508;
}
