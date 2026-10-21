#include "ctx.h"

extern u32 D_80142504_rc2Start;
extern u32 D_80142508_rc2Wait;

// Psy-Q LIBMCX symbol: _mcxChkRC2wait
s32 McxChkRC2wait_80142164(void) {
    u32 t;

    t = *(volatile u16 *)0x1F801120;
    if (t < D_80142504_rc2Start) {
        if (*(volatile u16 *)0x1F801128 != 0) {
            t += *(volatile u16 *)0x1F801128;
        } else {
            t += 0x10000;
        }
    }

    if (*(volatile u16 *)0x1F801124 & 0x200) {
        return (t - D_80142504_rc2Start) >= D_80142508_rc2Wait;
    }

    return ((t - D_80142504_rc2Start) >> 3) >= D_80142508_rc2Wait;
}
