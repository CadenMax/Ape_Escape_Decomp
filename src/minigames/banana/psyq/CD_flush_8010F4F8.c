#include "ctx.h"
#include "mini3_libcd.h"

extern volatile u8 *D_801179B8_cdReg0;
extern volatile u8 *D_801179C0_cdReg2;
extern volatile u8 *D_801179C4_cdReg3;
extern volatile u32 *D_801179C8_comDelay;
extern volatile u8 D_801179D0_cdIntrStatus[];

void CD_flush_8010F4F8(void) {
    volatile u8 *p;
    *D_801179B8_cdReg0 = 1;

    while (*D_801179C4_cdReg3 & 7) {
        *D_801179B8_cdReg0 = 1;
        *D_801179C4_cdReg3 = 7;
        *D_801179C0_cdReg2 = 7;
    }

    p = D_801179D0_cdIntrStatus;
    p[1] = p[2] = 0;
    p[0] = 2;
    *D_801179B8_cdReg0 = 0;
    *D_801179C4_cdReg3 = 0;
    *D_801179C8_comDelay = 0x1325;
}
