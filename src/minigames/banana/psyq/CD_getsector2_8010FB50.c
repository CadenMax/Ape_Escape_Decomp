// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_801176F4_cdReadyCallback
#include "ctx.h"
#include "libcd.h"
#include "mini3_libcd.h"

// Declared as `CdlCB D_801176F4_cdReadyCallback` (mini3_libcd.h declares `s32 D_801176F4_cdReadyCallback`): the shipped
// code in this file needs it.
extern CdlCB D_801176F4_cdReadyCallback;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
extern s32 D_8011799C_testParmNum;

s32 CD_getsector2_8010FB50(s32 addr, s32 size) {
    volatile s32 dummy;

    *D_801179B8_cdReg0 = 0;
    *D_801179C4_cdReg3 = 0x80;
    *D_801179EC_cdDelay = 0x21020843;
    *D_801179C8_comDelay = 0x1325;
    *D_801179F0_dmaDpcrCd |= 0x8000;
    *D_801179F4_cdDmaMadr = addr;
    *D_801179F8_cdDmaBcr = size | 0x10000;

    while (!(*D_801179B8_cdReg0 & 0x40)) {
    }

    *D_801179FC_cdDmaChcr = 0x11400100;
    dummy = *D_801179FC_cdDmaChcr;
    return 0;
}

void CD_set_test_parmnum_8010FC3C(s32 num) {
    D_8011799C_testParmNum = num;
}

void LibCd_callback_8010FC48(void) {
    u8 *p1;
    u8 *p0;
    u8 old;
    s32 st;

    p1 = &D_801179D0_cdIntrStatus[1];
    p0 = &D_801179D0_cdIntrStatus[0];
    old = *D_801179B8_cdReg0 & 3;

    for (;;) {
        st = LibCd_getintr_8010E5C0();
        if (st == 0) {
            break;
        }

        if (st & 4) {
            if (D_801176F4_cdReadyCallback != 0) {
                D_801176F4_cdReadyCallback(*p1, D_8011A6B0_cdReadyResult);
            }
        }

        if (st & 2) {
            if (D_801176F0_cdSyncCallback != 0) {
                D_801176F0_cdSyncCallback(*p0, D_8011A6A8_cdSyncResult);
            }
        }
    }

    *D_801179B8_cdReg0 = old;
}
