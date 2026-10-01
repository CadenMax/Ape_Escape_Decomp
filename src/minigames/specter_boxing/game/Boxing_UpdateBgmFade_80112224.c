#include "ctx.h"

typedef struct {
    u8 b[17];
} S17;

extern s16 D_800BCEC6_bgmFadeStep;
extern s16 D_800BCEBC_bgmSeq;
extern s16 D_800BCEC8_bgmVolume;
extern u8 D_80100040_errFmt[];
extern S17 D_8010004C_cdPrefix;
extern S17 D_80168FD0_pathBuf;
extern void Snd_SetSeqVolume_801280E0(s32, s32);
extern void func_80118958(u8 *, void *);
extern void func_801186B8(S17 *, void *);

void Boxing_UpdateBgmFade_80112224(void) {
    s16 old;

    if (D_800BCEC6_bgmFadeStep != 0 && D_800BCEBC_bgmSeq >= 0) {
        old = D_800BCEC8_bgmVolume;
        D_800BCEC8_bgmVolume += D_800BCEC6_bgmFadeStep;
        if (D_800BCEC8_bgmVolume < 0) {
            D_800BCEC6_bgmFadeStep = 0;
            D_800BCEC8_bgmVolume = 0;
        }
        if (D_800BCEC8_bgmVolume >= 0x1C00) {
            D_800BCEC8_bgmVolume = 0x1BFF;
            D_800BCEC6_bgmFadeStep = 0;
        }
        if ((old ^ D_800BCEC8_bgmVolume) & 0xFF80) {
            Snd_SetSeqVolume_801280E0(D_800BCEBC_bgmSeq, D_800BCEC8_bgmVolume >> 7);
        }
    }
}

void func_801122BC(void *arg) {
    if (arg != 0) {
        func_80118958(D_80100040_errFmt, arg);
    }
    *(s16 *)0x801FFFFF = 0;
}

S17 *func_801122EC(void *arg) {
    D_80168FD0_pathBuf = D_8010004C_cdPrefix;
    func_801186B8(&D_80168FD0_pathBuf, arg);
    return &D_80168FD0_pathBuf;
}
