#include "ctx.h"

extern volatile u8 *D_801179B8;
extern volatile u8 *D_801179C4;
extern volatile s32 *D_801179C8;
extern volatile s32 *D_801179EC;
extern volatile s32 *D_801179F0;
extern volatile s32 *D_801179F4;
extern volatile s32 *D_801179F8;
extern volatile s32 *D_801179FC;
extern s32 D_8011799C;
extern u8 D_801179D0[];
extern void (*D_801176F4_cdReadyCallback)(u8, u8 *);
extern void (*D_801176F0_cdSyncCallback)(u8, u8 *);
extern u8 D_8011A6B0_cdReadyResult[];
extern u8 D_8011A6A8_cdSyncResult[];
extern s32 func_8010E5C0(void);

s32 CD_getsector2_8010FB50(s32 addr, s32 size) {
    volatile s32 dummy;

    *D_801179B8 = 0;
    *D_801179C4 = 0x80;
    *D_801179EC = 0x21020843;
    *D_801179C8 = 0x1325;
    *D_801179F0 |= 0x8000;
    *D_801179F4 = addr;
    *D_801179F8 = size | 0x10000;
    while (!(*D_801179B8 & 0x40)) {
    }
    *D_801179FC = 0x11400100;
    dummy = *D_801179FC;
    return 0;
}

void func_8010FC3C(s32 arg0) {
    D_8011799C = arg0;
}

void func_8010FC48(void) {
    u8 *p1;
    u8 *p0;
    u8 old;
    s32 st;

    p1 = &D_801179D0[1];
    p0 = &D_801179D0[0];
    old = *D_801179B8 & 3;
    for (;;) {
        st = func_8010E5C0();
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
    *D_801179B8 = old;
}
