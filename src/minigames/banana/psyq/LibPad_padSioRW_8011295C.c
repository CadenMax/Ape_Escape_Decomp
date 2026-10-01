#include "ctx.h"

typedef struct {
    u8 data;
    u8 pad1[3];
    u16 stat;
    u16 pad6;
    u16 mode;
    u16 ctrl;
    u16 padC;
    u16 baud;
} Sio;

typedef struct {
    u8 pad0[0x3C];
    u8 *unk3C;
    u8 *unk40;
    u8 unk44;
    u8 unk45;
} Pad;

extern volatile Sio *D_80118C64_sioRegs;
extern volatile u32 *D_80118C60_intrStat;
extern s32 D_8011CD80_sioTimerStart;
extern s32 D_8011CD84_sioTimeout;
extern s32 func_80114884(void);

// Psy-Q LIBPAD _padSioRW (0.94 op match to main/mini1/mini2).
s32 LibPad_padSioRW_8011295C(Pad *p, s32 c) {
    s32 r;
    s32 mode;
    s32 t;

    if (c < 0) {
        r = D_80118C64_sioRegs->data;
        p->unk44 = 0xFF;
        p->unk45 = 1;
        *p->unk40 = ~c;
        while (!(D_80118C64_sioRegs->stat & 1)) {
        }
        while (!func_80114884()) {
        }
        D_80118C64_sioRegs->data = ~c;
    } else {
    mode = 0x88;
    if ((t = *p->unk3C, (t >> 4) == 8) && p->unk44 >= 9) {
        mode = 0x22;
    }
    D_8011CD84_sioTimeout = 0x1AE;
    D_8011CD80_sioTimerStart = *(volatile u16 *)0x1F801120;
    while (!(D_80118C64_sioRegs->stat & 2)) {
    }
    r = D_80118C64_sioRegs->data;
    D_80118C64_sioRegs->baud = mode;
    while (!(*D_80118C60_intrStat & 0x80)) {
        if (func_80114884()) {
            return -20;
        }
    }
    D_80118C64_sioRegs->data = c;
    p->unk45++;
    p->unk3C[p->unk44] = r;
    p->unk44++;
    }
    return r;
}
