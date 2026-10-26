#include "ctx.h"
#include "mini3_libpad.h"

extern SioRegs *D_80118C64_sioRegs;
extern volatile s32 *D_80118C60_intrStat;
extern u32 D_8011CD80_sioTimerStart;
extern u32 D_8011CD84_sioTimeout;
extern s32 D_80118C44_padSioState;
extern void setRC2wait(s32);
extern s32 chkRC2wait(void);

// Psy-Q LIBPAD _padSioRW2 (0.93 op match to main/mini1/mini2).
s32 LibPad_padSioRW2_80112B34(PadPort *p, s32 out) {
    s32 in;
    s32 baud;

    s32 id;

    id = *p->rxRaw;
    if ((id >> 4) == 8 && p->rxCount >= 9) {
        baud = 0x22;
    } else {
        baud = 0x88;
    }
    while (!(D_80118C64_sioRegs->stat & 2)) {
    }

    setRC2wait(400);
    in = D_80118C64_sioRegs->data & 0xFF;
    if (p->rxCount != 0 || (in >> 4) != 8) {
        D_80118C64_sioRegs->baud = baud;
    } else {
        D_80118C64_sioRegs->baud = 0x22;
    }

    if (!(*D_80118C60_intrStat & 0x80)) {
        do {
            u32 t = *(volatile u16 *)0x1F801120;
            if (t < D_8011CD80_sioTimerStart) {
                if (*(volatile u16 *)0x1F801128 != 0) {
                    t += *(volatile u16 *)0x1F801128;
                } else {
                    t += 0x10000;
                }
            }

            if (*(volatile u16 *)0x1F801124 & 0x200) {
                if (t - D_8011CD80_sioTimerStart >= D_8011CD84_sioTimeout) {
                    return -2;
                }
            }

            if ((t - D_8011CD80_sioTimerStart) >> 3 >= D_8011CD84_sioTimeout) {
                return -2;
            }
        } while (!(*D_80118C60_intrStat & 0x80));
    }

    if (p->curId != 8 && D_80118C44_padSioState == 2) {
        setRC2wait(0x3C);

        while (!chkRC2wait()) {
        }
    }

    D_80118C64_sioRegs->data = out;
    p->txCount++;

    if (*(volatile u8 *)&p->rxCount != 0xFF) {

        p->rxRaw[p->rxCount] = in;
    }

    p->rxCount++;
    return in;
}
