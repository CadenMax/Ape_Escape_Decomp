#include "ctx.h"

extern volatile u8 *D_801179B8;
extern volatile u8 *D_801179BC;
extern volatile u8 *D_801179C0;
extern volatile u8 *D_801179C4;
extern u8 D_80117711;
extern s32 D_801178B8[];
extern s32 D_801177B8[];
extern s32 D_80117700;
extern s32 D_80117704;
extern s32 D_80117708;
extern s32 D_801176FC;
extern char *D_80117718[];
typedef struct { u8 s0; u8 s1; u8 s2; } IntrStat;
extern volatile IntrStat D_801179D0[];
extern u8 D_8011A6A8[];
extern u8 D_8011A6B0[];
extern u8 D_8011A6B8[];
extern char D_801009B0[];
extern char D_801009BC[];
extern char D_801009D8[];
extern char D_801009EC[];
extern void func_8010B550();
extern void func_8010FD20();

static inline void cd_memcpy(u8 *dst, volatile u8 *src, s32 n)
{
    if (dst != 0) {
        while (--n != -1) {
            *dst++ = *src++;
        }
    }
}

// Psy-Q LIBCD bios.obj internal, same code as main's LIBCD_BIOS_0 (0x80024510, 0.99 op match): the CD-ROM interrupt handler that fills the result and status bytes.
s32 func_8010E5C0(void)
{
    volatile u8 intr;
    volatile u8 result[8];
    s32 err;
    s32 i;
    s32 j;
    s32 k;

    err = 0;
    *D_801179B8 = 1;
    intr = *D_801179C4 & 7;
    if (intr == 0) {
        return 0;
    }
    while (intr != (*D_801179C4 & 7)) {
        intr = *D_801179C4 & 7;
    }
    for (i = 0; i < 8; i++) {
        if (!(*D_801179B8 & 0x20)) {
            break;
        }
        result[i] = *D_801179BC;
    }
    for (j = i; j < 8; j++) {
        result[j] = 0;
    }
    *D_801179B8 = 1;
    *D_801179C4 = 7;
    *D_801179C0 = 7;
    if (intr != 3 || D_801178B8[D_80117711] != 0) {
        if (!(D_80117700 & 0x10) && (result[0] & 0x10)) {
            D_80117708++;
        }
        err = (D_80117700 = result[0]) & 0x1D;
        D_80117704 = result[1];
    }
    if (intr == 5 && D_801176FC > 0) {
        func_8010B550(D_801009B0);
        if (D_801176FC > 0) {
            func_8010B550(D_801009BC, D_80117718[D_80117711], D_80117700, D_80117704);
        }
    }
    switch (intr) {
    case 3:
        if (err) {
            D_801179D0->s0 = 5;
            cd_memcpy(D_8011A6A8, result, 8);
            return 2;
        }
        if (D_801177B8[D_80117711]) {
            D_801179D0->s0 = 3;
            cd_memcpy(D_8011A6A8, result, 8);
            return 1;
        }
        D_801179D0->s0 = 2;
        cd_memcpy(D_8011A6A8, result, 8);
        return 2;
    case 2:
        D_801179D0->s0 = err ? 5 : 2;
        cd_memcpy(D_8011A6A8, result, 8);
        return 2;
    case 1:
        if (err && i == 1) {
            err = 0;
        }
        if (err) {
            k = 5;
        } else {
            k = 1;
        }
        D_801179D0->s1 = k;
        cd_memcpy(D_8011A6B0, result, 8);
        *D_801179B8 = 0;
        *D_801179C4 = 0;
        return 4;
    case 4:
        D_801179D0->s1 = D_801179D0->s2 = 4;
        cd_memcpy(D_8011A6B8, result, 8);
        cd_memcpy(D_8011A6B0, result, 8);
        return 4;
    case 5:
        D_801179D0->s0 = D_801179D0->s1 = 5;
        cd_memcpy(D_8011A6A8, result, 8);
        cd_memcpy(D_8011A6B0, result, 8);
        return 6;
    default:
        func_8010FD20(D_801009D8);
        func_8010B550(D_801009EC, intr);
        return 0;
    }
}
