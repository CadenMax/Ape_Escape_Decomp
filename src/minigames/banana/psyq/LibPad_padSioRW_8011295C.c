#include "ctx.h"
#include "mini3_libpad.h"

extern volatile SioRegs *D_80118C64_sioRegs;
extern volatile u32 *D_80118C60_intrStat;
extern s32 D_8011CD80_sioTimerStart;
extern s32 D_8011CD84_sioTimeout;
extern s32 chkRC2wait(void);

// Psy-Q LIBPAD _padSioRW (0.94 op match to main/mini1/mini2).
s32 LibPad_padSioRW_8011295C(PadPort *p, s32 c) {
    s32 r;
    s32 mode;
    s32 t;

    if (c < 0) {
        r = D_80118C64_sioRegs->data;
        p->rxCount = 0xFF;
        p->txCount = 1;
        *p->txRaw = ~c;

        while (!(D_80118C64_sioRegs->stat & 1)) {
        }
        while (!chkRC2wait()) {
        }

        D_80118C64_sioRegs->data = ~c;
    } else {
    mode = 0x88;

    if ((t = *p->rxRaw, (t >> 4) == 8) && p->rxCount >= 9) {
        mode = 0x22;
    }

    D_8011CD84_sioTimeout = 0x1AE;
    D_8011CD80_sioTimerStart = *(volatile u16 *)0x1F801120;

    while (!(D_80118C64_sioRegs->stat & 2)) {
    }

    r = D_80118C64_sioRegs->data;
    D_80118C64_sioRegs->baud = mode;

    while (!(*D_80118C60_intrStat & 0x80)) {
        if (chkRC2wait()) {
            return -20;
        }
    }

    D_80118C64_sioRegs->data = c;
    p->txCount++;
    p->rxRaw[p->rxCount] = r;
    p->rxCount++;
    }

    return r;
}
