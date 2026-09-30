#include "ctx.h"

extern volatile u8 *D_801179B8;
extern volatile u8 *D_801179C0;
extern volatile u8 *D_801179C4;
extern volatile u32 *D_801179C8;
extern volatile u8 D_801179D0[];

void CD_flush_8010F4F8(void) {
    volatile u8 *p;
    *D_801179B8 = 1;
    while (*D_801179C4 & 7) {
        *D_801179B8 = 1;
        *D_801179C4 = 7;
        *D_801179C0 = 7;
    }
    p = D_801179D0;
    p[1] = p[2] = 0;
    p[0] = 2;
    *D_801179B8 = 0;
    *D_801179C4 = 0;
    *D_801179C8 = 0x1325;
}
