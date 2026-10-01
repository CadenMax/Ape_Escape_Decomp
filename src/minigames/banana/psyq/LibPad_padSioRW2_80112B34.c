#include "ctx.h"

typedef struct {
    volatile u8 data;
    u8 pad1[3];
    volatile u16 stat;
    volatile u16 mode;
    volatile u16 ctrl;
    u8 padA[4];
    volatile u16 baud;
} SioRegs;

typedef struct Pad {
    u8 pad0[0x3C];
    u8 *unk3C;
    u8 pad40[0x44 - 0x40];
    u8 unk44;
    u8 unk45;
    u8 pad46[0xE8 - 0x46];
    u8 unkE8;
} Pad;

extern SioRegs *D_80118C64_sioRegs;
extern volatile s32 *D_80118C60_intrStat;
extern u32 D_8011CD80_sioTimerStart;
extern u32 D_8011CD84_sioTimeout;
extern s32 D_80118C44_padSioState;
extern void func_80114864(s32);
extern s32 func_80114884(void);

// Psy-Q LIBPAD _padSioRW2 (0.93 op match to main/mini1/mini2).
s32 LibPad_padSioRW2_80112B34(Pad *p, s32 out) {
    s32 in;
    s32 baud;

    s32 id;

    id = *p->unk3C;
    if ((id >> 4) == 8 && p->unk44 >= 9) {
        baud = 0x22;
    } else {
        baud = 0x88;
    }
    while (!(D_80118C64_sioRegs->stat & 2)) {
    }
    func_80114864(400);
    in = D_80118C64_sioRegs->data & 0xFF;
    if (p->unk44 != 0 || (in >> 4) != 8) {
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
    if (p->unkE8 != 8 && D_80118C44_padSioState == 2) {
        func_80114864(0x3C);
        while (!func_80114884()) {
        }
    }
    D_80118C64_sioRegs->data = out;
    p->unk45++;
    if (*(volatile u8 *)&p->unk44 != 0xFF) {

        p->unk3C[p->unk44] = in;
    }
    p->unk44++;
    return in;
}
