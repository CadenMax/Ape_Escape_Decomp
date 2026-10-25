#include "ctx.h"

typedef struct {
    u8 b[17];
} S17;

extern s16 D_80135DCA_bgmFadeStep;
extern s16 D_80135DC0_bgmSeq;
extern s16 D_80135DCC_bgmVolume;
extern u8 D_80100040_errFmt[];
extern S17 D_8010004C_cdPrefix;
extern S17 D_80168FD0_pathBuf;
extern s16 Snd_SetSeqVolume_801280E0(s16 seq, s16 vol);
extern void printf(u8 *, void *);
extern void strcat(S17 *, void *);

void Boxing_UpdateBgmFade_80112224(void) {
    s16 old;

    if (D_80135DCA_bgmFadeStep != 0 && D_80135DC0_bgmSeq >= 0) {
        old = D_80135DCC_bgmVolume;
        D_80135DCC_bgmVolume += D_80135DCA_bgmFadeStep;
        if (D_80135DCC_bgmVolume < 0) {
            D_80135DCA_bgmFadeStep = 0;
            D_80135DCC_bgmVolume = 0;
        }

        if (D_80135DCC_bgmVolume >= 0x1C00) {
            D_80135DCC_bgmVolume = 0x1BFF;
            D_80135DCA_bgmFadeStep = 0;
        }

        if ((old ^ D_80135DCC_bgmVolume) & 0xFF80) {
            Snd_SetSeqVolume_801280E0(D_80135DC0_bgmSeq, D_80135DCC_bgmVolume >> 7);
        }
    }
}

void func_801122BC(void *arg) {
    if (arg != 0) {
        printf(D_80100040_errFmt, arg);
    }

    *(s16 *)0x801FFFFF = 0;
}

S17 *func_801122EC(void *arg) {
    D_80168FD0_pathBuf = D_8010004C_cdPrefix;
    strcat(&D_80168FD0_pathBuf, arg);
    return &D_80168FD0_pathBuf;
}
