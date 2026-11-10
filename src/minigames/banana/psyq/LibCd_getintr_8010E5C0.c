// These are declared below as this file's shipped code needs them, not from their headers.
#define DECLARES_D_80117700_cdStatus
#define DECLARES_D_801179D0_cdIntrStatus
#include "ctx.h"
#include "libc.h"
#include "mini3_libcd.h"

// Declared as `s32 D_80117700_cdStatus` (mini3_libcd.h declares `u8 D_80117700_cdStatus`): the shipped code in this
// file needs it.
extern s32 D_80117700_cdStatus;

// Data only this file uses. A definition here is placed at its original address; what is still extern
// lives in the image's disassembly.
// per CD command, 32 words: nonzero = an Acknowledge interrupt (intr 3, cdIntrNames) stores result bytes 0/1 in cdStatus/cdStatus1; 0 only for commands 0x10/0x11 (GetlocL/GetlocP)
s32 D_801178B8_cdAckSetsStatus[] = {
    1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 0, 0, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1, 1,
};
// per CD command, 32 words; the 32 words after it (to D_801178B8_cdAckSetsStatus) are another per-command table, read
// by Sony's CD_cw (0x8010F064, linked from LIBCD): when its word is nonzero it zeroes byte 1 of D_801179D0_cdIntrStatus
s32 D_801177B8_ComAttr[] = {
    0, 0, 0, 0, 0, 0, 0, 1, 1, 1, 1, 0, 0, 0, 0, 0, 0, 0, 1, 0, 0, 1, 1, 0, 0, 0, 1, 0, 0, 0, 0, 0,
};
s32 D_80117708_cdShellOpenCount = 0;
extern u8 D_8011A6B8_cdDataEndResult[];
char D_801009B0_diskErrorStr[] = "DiskError: ";
char D_801009BC_cdComErrorFmt[] = "com=%s,code=(%02x:%02x)\n";
char D_801009D8_cdUnknownIntrStr[] = "CDROM: unknown intr";
char D_801009EC_cdUnknownIntrNumFmt[] = "(%d)\n";

// D_801179D0_cdIntrStatus, declared u8[] where the other libcd functions index it: as a struct here, because the
// bytes fold the member offset into the store (sb 1(v0)), which an array element folds into the address
typedef struct { u8 s0; u8 s1; u8 s2; } IntrStat;

// Declared as `volatile IntrStat D_801179D0_cdIntrStatus[]` (mini3_libcd.h declares `u8 D_801179D0_cdIntrStatus[]`):
// the shipped code in this file needs it.
extern volatile IntrStat D_801179D0_cdIntrStatus[];

static inline void cd_memcpy(u8 *dst, volatile u8 *src, s32 n)
{
    if (dst != 0) {
        while (--n != -1) {
            *dst++ = *src++;
        }
    }
}

// Psy-Q LIBCD bios.obj internal, nearly the same code as main's LIBCD_BIOS_0 (0x80024510, 0.99 op match): reads and acknowledges one pending CD-ROM interrupt, updates the status bytes and copies the result bytes; returns 0 when none is pending. The interrupt handler LibCd_callback_8010FC48 calls it in a loop.
s32 LibCd_getintr_8010E5C0(void)
{
    volatile u8 intr;
    volatile u8 result[8];
    s32 err;
    s32 i;
    s32 j;
    s32 k;

    err = 0;
    *D_801179B8_cdReg0 = 1;
    intr = *D_801179C4_cdReg3 & 7;
    if (intr == 0) {
        return 0;
    }
    while (intr != (*D_801179C4_cdReg3 & 7)) {
        intr = *D_801179C4_cdReg3 & 7;
    }

    for (i = 0; i < 8; i++) {
        if (!(*D_801179B8_cdReg0 & 0x20)) {
            break;
        }

        result[i] = *D_801179BC_cdReg1;
    }

    for (j = i; j < 8; j++) {
        result[j] = 0;
    }

    *D_801179B8_cdReg0 = 1;
    *D_801179C4_cdReg3 = 7;
    *D_801179C0_cdReg2 = 7;

    if (intr != 3 || D_801178B8_cdAckSetsStatus[D_80117711_cdLastCom] != 0) {
        if (!(D_80117700_cdStatus & 0x10) && (result[0] & 0x10)) {
            D_80117708_cdShellOpenCount++;
        }

        err = (D_80117700_cdStatus = result[0]) & 0x1D;
        D_80117704_cdStatus1 = result[1];
    }

    if (intr == 5 && D_801176FC_cdDebugLevel > 0) {
        printf(D_801009B0_diskErrorStr);

        if (D_801176FC_cdDebugLevel > 0) {
            printf(D_801009BC_cdComErrorFmt, D_80117718_cdComNames[D_80117711_cdLastCom], D_80117700_cdStatus, D_80117704_cdStatus1);
        }
    }

    switch (intr) {
    case 3:
        if (err) {
            D_801179D0_cdIntrStatus->s0 = 5;
            cd_memcpy(D_8011A6A8_cdSyncResult, result, 8);
            return 2;
        }

        if (D_801177B8_ComAttr[D_80117711_cdLastCom]) {
            D_801179D0_cdIntrStatus->s0 = 3;
            cd_memcpy(D_8011A6A8_cdSyncResult, result, 8);
            return 1;
        }

        D_801179D0_cdIntrStatus->s0 = 2;
        cd_memcpy(D_8011A6A8_cdSyncResult, result, 8);
        return 2;
    case 2:
        D_801179D0_cdIntrStatus->s0 = err ? 5 : 2;
        cd_memcpy(D_8011A6A8_cdSyncResult, result, 8);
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

        D_801179D0_cdIntrStatus->s1 = k;
        cd_memcpy(D_8011A6B0_cdReadyResult, result, 8);
        *D_801179B8_cdReg0 = 0;
        *D_801179C4_cdReg3 = 0;
        return 4;
    case 4:
        D_801179D0_cdIntrStatus->s1 = D_801179D0_cdIntrStatus->s2 = 4;
        cd_memcpy(D_8011A6B8_cdDataEndResult, result, 8);
        cd_memcpy(D_8011A6B0_cdReadyResult, result, 8);
        return 4;
    case 5:
        D_801179D0_cdIntrStatus->s0 = D_801179D0_cdIntrStatus->s1 = 5;
        cd_memcpy(D_8011A6A8_cdSyncResult, result, 8);
        cd_memcpy(D_8011A6B0_cdReadyResult, result, 8);
        return 6;
    default:
        puts(D_801009D8_cdUnknownIntrStr);
        printf(D_801009EC_cdUnknownIntrNumFmt, intr);
        return 0;
    }
}
